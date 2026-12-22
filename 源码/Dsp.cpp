#include "Dsp.h"
#include <algorithm>
#include <cmath>
#include <complex>
#include <numeric>

namespace dsp {
double target(const Config& c, bool bp, double hz) {
    double distance = std::abs(std::abs(hz) - (bp ? 1000.0 : 0.0)) / c.bandwidth;
    if (c.method == Method::Window) return distance <= 400 ? 1 : 0;
    return std::clamp((300-distance)/200,0.0,1.0);
}
double gain(const Signal& h,double f,int fs) {
    std::complex<double> sum{};
    for (size_t n=0;n<h.size();++n)
        sum += h[n]*std::polar(1.0,-2*pi*f*n/fs);
    return std::abs(sum);
}
Signal design(const Config& c,bool bp) {
    const int length=c.order+1;
    const double delay=c.order/2.0;
    Signal h(length);
    for(int n=0;n<length;++n) {
        double t=n-delay;
        if(c.method==Method::Frequency) {
            // Conjugate frequency pairs. A Type-II FIR has zero Nyquist gain.
            double v=target(c,bp,0);
            for(int k=1;k<=(length-1)/2;++k)
                v+=2*target(c,bp,double(k)*c.fs/length)*std::cos(2*pi*k*t/length);
            h[n]=v/length;
        } else {
            double fc=400*c.bandwidth;
            auto ideal=[&](double f){return t==0 ? 2*f/c.fs : std::sin(2*pi*f*t/c.fs)/(pi*t);};
            double phi=2*pi*n/c.order;
            double win[]={1.,0.5-0.5*std::cos(phi),0.54-0.46*std::cos(phi),
                          0.42-0.5*std::cos(phi)+0.08*std::cos(2*phi)};
            h[n]=win[c.window]*(bp ? ideal(std::min(1000+fc,c.fs/2.0))-ideal(1000-fc) : ideal(fc));
        }
    }
    // Normalize DC / carrier gain, except where Nyquist structurally forces a null.
    double ref=gain(h,bp?1000:0,c.fs);
    if(ref>0.05) for(double& v:h) v/=ref;
    return h;
}
static Signal filter(const Signal& x,const Signal& h) {
    Signal out(x.size()),padded(x.size()+h.size()+2);
    const size_t whole=(h.size()-1)/2;
    std::copy(x.begin(),x.end(),padded.begin()+h.size()-1-whole);
    // Symmetric taps permit forward dot products. Average adjacent outputs for half-sample delay.
    for(size_t i=0;i<x.size();++i)
        out[i]=std::inner_product(h.begin(),h.end(),padded.begin()+i,0.);
    if(h.size()%2==0) for(size_t i=0;i+1<out.size();++i) out[i]=(out[i]+out[i+1])*0.5;
    return out;
}
Channel::Channel(Config cfg):c(cfg),low(design(c,false)),band(design(c,true)) {}
Result Channel::run(const Bits& bits,double db,bool ebn0,std::mt19937& rng,bool collect) const {
    Result result{};
    int sps=c.fs/200, guard=((3*c.order+sps-1)/sps+1)*sps;
    int count=int(bits.size())*sps,total=count+2*guard;
    Signal base(total);
    for(int i=0;i<total;++i) base[i]=2*bits[std::clamp(i-guard,0,count-1)/sps]-1;
    Signal shaped=filter(base,low),tx(total),lo(total),lo0;
    if(c.mod==Mod::Fsk) lo0.resize(total);
    for(int i=0;i<total;++i) {
        double t=2*pi*(i-guard)/c.fs;
        lo[i]=std::cos((c.mod==Mod::Fsk?1100:1000)*t);
        if(c.mod==Mod::Fsk) {
            lo0[i]=std::cos(900*t);
            tx[i]=0.5*((1+shaped[i])*lo[i]+(1-shaped[i])*lo0[i]);
        } else tx[i]=lo[i]*(c.mod==Mod::Ask?(1+shaped[i])*0.5:shaped[i]);
    }
    double power=std::inner_product(tx.begin()+guard,tx.begin()+guard+count,tx.begin()+guard,0.)/count;
    // The all-zero OOK message has no measurable SNR. Use equiprobable OOK reference power.
    if(c.mod==Mod::Ask && power<1e-12) power=0.25;
    double sigma=std::sqrt(power*(ebn0?sps*0.5:1.)*std::pow(10.,-db/10.));
    std::normal_distribution<double> gaussian;
    Signal noise(total),received(total);
    for(int i=0;i<total;++i){noise[i]=sigma*gaussian(rng);received[i]=tx[i]+noise[i];}
    Signal passed=filter(received,band),mixed(total);
    for(int i=0;i<total;++i)
        mixed[i]=2*passed[i]*(c.mod==Mod::Fsk?lo[i]-lo0[i]:lo[i]);
    Signal output=filter(mixed,low),decided(count);
    result.threshold=c.mod==Mod::Ask?0.5:0;
    for(size_t b=0;b<bits.size();++b) {
        int mid=guard+int(b)*sps+sps/2;
        double sample=output[mid];
        int decision=sample>=result.threshold;
        result.bits.push_back(decision);
        if(collect) {
            result.sampleValues.push_back(sample);
            std::fill_n(decided.begin()+b*sps,sps,2*decision-1);
        }
    }
    if(collect) {
        if(c.mod==Mod::Fsk) {
            for(int branch=0;branch<2;++branch){
                const Signal& oscillator=branch==0?lo0:lo;
                Signal component(total);
                for(int i=0;i<total;++i)component[i]=2*passed[i]*oscillator[i];
                auto baseband=filter(component,low);
                result.fskMixed[branch].assign(component.begin()+guard,component.begin()+guard+count);
                result.fskBaseband[branch].assign(baseband.begin()+guard,baseband.begin()+guard+count);
            }
        }
        const Signal* traces[]={&base,&shaped,&tx,&noise,&received,&passed,&mixed,&output};
        for(int k=0;k<8;++k)result.stages[k].assign(traces[k]->begin()+guard,traces[k]->begin()+guard+count);
        result.stages[8]=std::move(decided);
    }
    return result;
}

Signal spectrum(const Signal& x,int& n) {
    n=1;while(n<int(x.size())) n*=2;
    std::vector<std::complex<double>> a(n);
    std::copy(x.begin(),x.end(),a.begin());
    for(int i=1,j=0;i<n;++i){
        int bit=n>>1;for(;j&bit;bit>>=1)j^=bit;
        j^=bit;if(i<j)std::swap(a[i],a[j]);
    }
    for(int len=2;len<=n;len*=2){
        auto step=std::polar(1.,-2*pi/len);
        for(int i=0;i<n;i+=len){
            std::complex<double> w=1;
            for(int j=0;j<len/2;++j){
                auto u=a[i+j],v=a[i+j+len/2]*w;
                a[i+j]=u+v;a[i+j+len/2]=u-v;w*=step;
            }
        }
    }
    Signal out(n/2+1);
    for(int k=0;k<=n/2;++k)out[k]=std::abs(a[k])*(k==0||k==n/2?1.:2.)/x.size();
    return out;
}
}

