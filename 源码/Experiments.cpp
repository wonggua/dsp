#include "Experiments.h"
#include <algorithm>
#include <cmath>
#include <complex>
#include <functional>
#include <limits>
#include <queue>

namespace lab {
using dsp::Bits;
using dsp::Signal;
using dsp::pi;
static QString num(double x,int precision=5){return QString::number(x,'g',precision);}
static QString word(int x,int width=4){return QString::number(x,2).rightJustified(width,'0');}
static QString bitString(const Bits& b){
    QString s;for(int x:b)s+=x?'1':'0';return s;
}
static Bits idBits(const QString& id){
    Bits b;for(QChar c:id)for(int k=3;k>=0;--k)b.push_back((c.digitValue()>>k)&1);
    return b;
}
static QString recoveredId(const Bits& b){
    QString s;
    for(int i=0;i<16;i+=4){
        int v=8*b[i]+4*b[i+1]+2*b[i+2]+b[i+3];
        s+=v<10?QChar('0'+v):QChar('?');
    }
    return s;
}
static int distance(int a,int b){
    int n=0;for(int z=a^b;z;z>>=1)n+=z&1;return n;
}
static Output codes(){
    Output o;o.title="四位量化码及相邻电平的码距";
    o.summary="16 个等距量化级按从低到高排列。折叠码首位为极性（负 0、正 1），后三位表示幅度。第 7、8 级分处零点两侧。";
    o.headers=QStringList{"量化级","自然二进制","格雷码","折叠二进制","码距（自/格/折）"};
    o.x="相邻电平的较高一级";o.y="变化位数";
    o.curves={{"自然二进制",{},Mark::Bars},{"格雷码",{},Mark::Bars},{"折叠二进制",{},Mark::Bars}};
    std::array<int,3> previous{};
    for(int k=0;k<16;++k){
        std::array<int,3> v{k,k^(k>>1),k<8?7-k:k};
        QStringList ds;
        if(k)for(int j=0;j<3;++j){int h=distance(v[j],previous[j]);ds<<QString::number(h);o.curves[j].points.append({double(k),double(h)});}
        o.rows.append({QString::number(k),word(v[0]),word(v[1]),word(v[2]),k?ds.join(" / "):"—"});
        previous=v;
    }
    return o;
}
struct Node {int weight,symbol,left,right;};
struct Book{
    std::vector<Node> nodes;
    std::array<QString,10> dictionary;
    std::array<int,10> counts{};
};
static Book makeBook(const QString& text){
    Book book;
    auto& counts=book.counts;auto& nodes=book.nodes;
    for(auto c:text)++counts[c.digitValue()];
    using Entry=std::pair<int,int>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> heap;
    for(int i=0;i<10;++i)if(counts[i]){
        heap.emplace(counts[i],int(nodes.size()));nodes.push_back({counts[i],i,-1,-1});
    }
    while(heap.size()>1){
        auto left=heap.top();heap.pop();auto right=heap.top();heap.pop();
        int weight=left.first+right.first;heap.emplace(weight,int(nodes.size()));
        nodes.push_back({weight,-1,left.second,right.second});
    }
    int root=heap.top().second;
    std::function<void(int,QString)> visit=[&](int i,QString prefix){
        auto node=nodes[i];if(node.symbol>=0){book.dictionary[node.symbol]=prefix.isEmpty()?"0":prefix;return;}
        visit(node.left,prefix+"0");visit(node.right,prefix+"1");
    };
    visit(root,{});
    return book;
}
static QString compress(const QString& text,const Book& book){
    QString coded;for(auto c:text)coded+=book.dictionary[c.digitValue()];return coded;
}
static QString decompress(const QString& coded,const Book& book){
    const auto& nodes=book.nodes;int root=int(nodes.size())-1;
    QString decoded;
    int cursor=root;
    for(auto bit:coded){
        if(nodes[root].symbol<0)cursor=bit=='0'?nodes[cursor].left:nodes[cursor].right;
        else if(bit!='0'){decoded+='?';continue;}
        if(nodes[cursor].symbol>=0){decoded+=QChar('0'+nodes[cursor].symbol);cursor=root;}
    }
    if(cursor!=root)decoded+='?';
    return decoded;
}
static Output huffman(const QString& text){
    Output o;o.title="霍夫曼编码与逐符号译码";o.x="数字符号";o.y="出现次数";
    o.headers=QStringList{"数字","次数","概率","前缀码","码长"};
    Book book=makeBook(text);
    const auto& counts=book.counts;const auto& dictionary=book.dictionary;
    auto coded=compress(text,book),decoded=decompress(coded,book);
    Curve histogram{"符号频数",{},Mark::Bars};
    for(int i=0;i<10;++i)histogram.points.append({double(i),double(counts[i])});
    for(int i=0;i<10;++i)if(counts[i]){
        o.rows.append({QString::number(i),QString::number(counts[i]),num(double(counts[i])/text.size()),dictionary[i],QString::number(dictionary[i].size())});
    }
    o.curves={histogram};
    o.summary=QString("BCD %1 bit，霍夫曼净荷 %2 bit，平均码长 %3 bit/符号（不计码表）。解码%4。\n码流 %5　译文 %6")
        .arg(text.size()*4).arg(coded.size()).arg(num(double(coded.size())/text.size())).arg(decoded==text?"一致":"失败")
        .arg(coded.size()>64?coded.left(64)+"…":coded,decoded.size()>40?decoded.left(40)+"…":decoded);
    return o;
}
static Bits hamming(const Bits& d){
    return {d[0]^d[1]^d[3],d[0]^d[2]^d[3],d[0],d[1]^d[2]^d[3],d[1],d[2],d[3]};
}
static Bits correct(Bits v){
    int syndrome=0;for(int k=0;k<7;++k)if(v[k])syndrome^=k+1;
    if(syndrome)v[syndrome-1]^=1;
    return {v[2],v[4],v[5],v[6]};
}
static std::array<int,2> branchBits(int state,int bit){
    int reg=2*state+bit;
    return {((reg>>2)^(reg>>1)^reg)&1,((reg>>2)^reg)&1};
}
static Bits convolutional(const Bits& data){
    Bits output;int state=0;
    for(size_t k=0;k<data.size()+2;++k){
        int bit=k<data.size()?data[k]:0;
        auto pair=branchBits(state,bit);output.insert(output.end(),pair.begin(),pair.end());
        state=(2*state+bit)&3;
    }
    return output;
}
static Bits viterbi(const Bits& rx){
    int steps=int(rx.size())/2;
    std::vector<std::array<int,4>> parent(steps);
    constexpr int inf=1000000;
    std::array<int,4> cost{0,inf,inf,inf};
    for(int k=0;k<steps;++k){
        std::array<int,4> next{inf,inf,inf,inf};
        for(int s=0;s<4;++s)for(int bit=0;bit<2;++bit){
            auto pair=branchBits(s,bit);int dest=(2*s+bit)&3;
            int candidate=cost[s]+(pair[0]!=rx[2*k])+(pair[1]!=rx[2*k+1]);
            if(candidate<next[dest]){next[dest]=candidate;parent[k][dest]=s;}
        }
        cost=next;
    }
    int state=0;Bits decoded(steps);
    for(int k=steps-1;k>=0;--k){decoded[k]=state&1;state=parent[k][state];}
    decoded.resize(steps-2);return decoded;
}
static Output fec(const Input& in){
    Output o;o.title="不同编码方式的误码率对比";
    o.headers=QStringList{"编码","码率","发送位数","信道错位数","译后错位数","译后 BER"};
    o.x="信息比特 Eb/N₀ / dB";o.y="误码率";
    QStringList names{"无编码","三重重复","汉明 (7,4)","卷积码 (7,5)"};
    for(int mode=0;mode<4;++mode){
        Curve c{names[mode],{}};
        for(int offset=-4;offset<=4;offset+=2){
            double db=in.db+offset;
            std::mt19937 source(in.seed),noise(in.seed+1);std::normal_distribution<double> normal;
            int raw=0,wrong=0,total=0;
            double rate=mode==0?1.:mode==1?1./3:mode==2?4./7:4096./8196;
            double sigma=std::sqrt(0.5/(rate*std::pow(10.,db/10)));
            int block=mode==3?4096:4;
            for(int n=0;n<4096;n+=block){
                Bits d(block),tx,rx,decoded;for(int& bit:d)bit=source()&1;
                if(mode==3)tx=convolutional(d);
                else if(mode==2)tx=hamming(d);
                else for(int bit:d)tx.insert(tx.end(),mode==1?3:1,bit);
                for(int bit:tx){int det=((2*bit-1)+sigma*normal(noise))>=0;raw+=det!=bit;rx.push_back(det);}
                if(mode==3)decoded=viterbi(rx);
                else if(mode==2)decoded=correct(rx);
                else if(mode==1)for(int k=0;k<12;k+=3)decoded.push_back(rx[k]+rx[k+1]+rx[k+2]>=2);
                else decoded=rx;
                for(int k=0;k<block;++k)wrong+=decoded[k]!=d[k];
                total+=int(tx.size());
            }
            c.points.append({db,wrong/4096.});
            if(offset==0)o.rows.append({names[mode],mode==0?"1":mode==1?"1/3":mode==2?"4/7":"4096/8196",QString::number(total),QString::number(raw),QString::number(wrong),num(wrong/4096.)});
        }
        o.curves.append(c);
    }
    o.summary=QString("表中为 %1 dB。四种方案均发送 4096 个相同的信息位，按实际码率统一信息比特能量。卷积码约束长度 3，末尾补两位归零，采用硬判决维特比译码。").arg(num(in.db));
    return o;
}
using IQ=std::complex<double>;
static Output modulation(const Input& in,bool qam){
    Output o;o.title=qam?"16-QAM 相干解调与星座图":"二进制 DPSK 差分解调";
    o.headers=qam?QStringList{"符号","发送四位","发送 I / Q","接收 I / Q","判决四位"}:QStringList{"比特","发送位","相邻符号相关量","判决位"};
    Bits payload=idBits(in.id);std::mt19937 src(in.seed),rng(in.seed+1);
    while(payload.size()<512)payload.push_back(src()&1);
    Bits out;int sps=in.cfg.fs/200;int per=qam?4:1;
    double levels[]={-3,-1,3,1}; // Gray labels 00,01,10,11.
    const double scale=std::sqrt(10.);
    Curve cloud{qam?"接收星座":"相关判决量",{},qam?Mark::Cloud:Mark::Stem},reference{"理想星座",{},Mark::Target};
    if(qam)for(double i:levels)for(double q:levels)reference.points.append({i/scale,q/scale});
    auto slicer=[&](double v){int best=0;for(int i=1;i<4;++i)if(std::abs(v-levels[i]/scale)<std::abs(v-levels[best]/scale))best=i;return best;};
    double phase=1;
    IQ previous;
    // Unit average symbol energy; sampled real passband cos/sin each has mean square 1/2.
    std::normal_distribution<double> normal;
    double sigma=std::sqrt(sps/(4.*per*std::pow(10.,in.db/10)));
    for(int k=qam?0:-1;k<int(payload.size())/per;++k){
        IQ tx;
        if(qam)tx={levels[2*payload[4*k]+payload[4*k+1]]/scale,levels[2*payload[4*k+2]+payload[4*k+3]]/scale};
        else{if(k>=0&&payload[k])phase=-phase;tx={phase,0};}
        IQ rx{};
        for(int j=0;j<sps;++j){
            double angle=2*pi*1000*j/in.cfg.fs,co=std::cos(angle),si=std::sin(angle);
            double sample=tx.real()*co-tx.imag()*si+sigma*normal(rng);
            rx+=sample*IQ(co,-si)*(2./sps);
        }
        if(k<0){previous=rx;continue;}
        if(qam){
            int a=slicer(rx.real()),b=slicer(rx.imag());Bits det{a>>1,a&1,b>>1,b&1};
            out.insert(out.end(),det.begin(),det.end());cloud.points.append({rx.real(),rx.imag()});
            if(k<16)o.rows.append({QString::number(k+1),bitString(Bits(payload.begin()+4*k,payload.begin()+4*k+4)),num(tx.real(),3)+" / "+num(tx.imag(),3),num(rx.real(),3)+" / "+num(rx.imag(),3),bitString(det)});
        }else{
            double metric=(rx*std::conj(previous)).real();int bit=metric<0;out.push_back(bit);previous=rx;
            if(k<32)cloud.points.append({double(k+1),metric});
            if(k<16)o.rows.append({QString::number(k+1),QString::number(payload[k]),num(metric),QString::number(bit)});
        }
    }
    int wrong=0;for(size_t k=0;k<out.size();++k)wrong+=out[k]!=payload[k];
    o.curves.append(cloud);if(qam)o.curves.append(reference);
    else o.curves.append({"零门限",{{1,0},{32,0}},Mark::Guide});
    o.x=qam?"同相 I":"比特序号";o.y=qam?"正交 Q":"相关量";
    o.summary=QString("发送学号 %1，接收 %2。512 个信息位中错 %3 位，Eb/N₀ = %4 dB。%5")
        .arg(in.id,recoveredId(out)).arg(wrong).arg(num(in.db),qam?"每符号 4 bit，I/Q 两轴采用格雷标记；表列前 16 个符号。":"首符号为参考；相邻符号相关量小于零判 1，图示前 32 位。");
    return o;
}
static Output eyeDiagram(const Input& in){
    int sps=in.cfg.fs/200;std::mt19937 src(in.seed),noise(in.seed+1),delayRng(in.seed+2);
    Bits prefix(40);for(int& b:prefix)b=src()&1;
    Bits data=idBits(in.id);while(data.size()<256)data.push_back(src()&1);
    Bits frame=prefix;frame.insert(frame.end(),data.begin(),data.end());
    dsp::Channel channel(in.cfg);
    auto observed=channel.run(frame,in.db,false,noise);
    std::mt19937 unused(0);
    auto known=channel.run(prefix,std::numeric_limits<double>::infinity(),false,unused);
    int maxDelay=in.delay*sps;int actual=std::uniform_int_distribution<int>(0,maxDelay)(delayRng);
    Signal delayed(actual,0);auto& base=observed.stages[7];delayed.insert(delayed.end(),base.begin(),base.end());
    delayed.resize(base.size()+maxDelay+sps,0);
    // Match only the interior of the known preamble, without using payload or true offset.
    int begin=5*sps,end=35*sps,best=0;double bestScore=-2;
    for(int lag=0;lag<=maxDelay;++lag){
        double ab=0,aa=0,bb=0;
        for(int j=begin;j<end;++j){
            double a=known.stages[7][j]-known.threshold,b=delayed[lag+j]-observed.threshold;
            ab+=a*b;aa+=a*a;bb+=b*b;
        }
        double score=ab/std::sqrt(std::max(1e-18,aa*bb));
        if(score>bestScore){bestScore=score;best=lag;}
    }
    int start=int(prefix.size())*sps;
    Output o;o.headers=QStringList{"定时与判决","估计偏移（点）","接收学号","错误位 / 256","BER"};
    auto assess=[&](QString label,int lag,int phase,bool average){
        Bits rx;int wrong=0;
        for(int k=0;k<int(data.size());++k){
            int j=start+k*sps+lag;double statistic=delayed[j+phase];
            if(average){statistic=0;for(int q=sps/4;q<3*sps/4;++q)statistic+=delayed[j+q];statistic/=(3*sps/4-sps/4);}
            rx.push_back(statistic>=observed.threshold);wrong+=rx.back()!=data[k];
        }
        o.rows.append({label,QString::number(lag),recoveredId(rx),QString::number(wrong),num(wrong/256.)});
    };
    assess("未同步／中心",0,sps/2,false);assess("同步／边缘",best,0,false);
    assess("同步／中心",best,sps/2,false);assess("同步／中段均值",best,0,true);
    o.summary=QString("帧到达偏移 %1 点（%2 ms），前导估计 %3 点，偏差 %4 点。每帧随机一次，载波已同步。表中比较同一段接收基带的四种判决。")
        .arg(actual).arg(num(actual*1000./in.cfg.fs)).arg(best).arg(best-actual);
    o.title="接收基带眼图与抽样相位";o.x="相对时间 / 码元周期";o.y="幅度";
    Curve traces{"双码元轨迹",{},Mark::Eye},samples{"中心抽样",{},Mark::Sample};
    for(int k=0;k<96;k+=2){
        int off=start+best+k*sps;
        for(int j=0;j<2*sps;++j)traces.points.append({double(j)/sps,delayed[off+j]});
        traces.points.append({0,std::numeric_limits<double>::quiet_NaN()});
        for(int j:{sps/2,3*sps/2})samples.points.append({double(j)/sps,delayed[off+j]});
    }
    o.curves={traces,samples,{"判决门限",{{0,observed.threshold},{2,observed.threshold}},Mark::Guide}};
    return o;
}
Output run(Kind kind,const Input& in){
    switch(kind){
    case Codes:return codes();
    case Huffman:return huffman(in.source);
    case Fec:return fec(in);
    case Dpsk:case Qam:return modulation(in,kind==Qam);
    case Eye:return eyeDiagram(in);
    }
    return {};
}
bool verify(){
    for(int d=0;d<16;++d){
        Bits b{d>>3,(d>>2)&1,(d>>1)&1,d&1};
        for(int k=0;k<7;++k){auto code=hamming(b);code[k]^=1;if(correct(code)!=b)return false;}
        auto conv=convolutional(b);
        for(size_t k=0;k<conv.size();++k){auto damaged=conv;damaged[k]^=1;if(viterbi(damaged)!=b)return false;}
    }
    Input in{{},"0316","031600000111",75,731,2};
    for(auto source:{QString("7"),QString("031603160"),QString("0123456789")}){
        in.source=source;if(!huffman(in.source).summary.contains("解码一致"))return false;
    }
    if(!modulation(in,false).summary.contains("接收 0316。512 个信息位中错 0 位"))return false;
    if(!modulation(in,true).summary.contains("接收 0316。512 个信息位中错 0 位"))return false;
    auto t=eyeDiagram(in);
    if(t.curves.size()!=3||t.rows.size()!=4||t.rows[2][3]!="0"||t.rows[2][2]!="0316")return false;
    for(int j=1;j<16;++j)if(distance(j^(j>>1),(j-1)^((j-1)>>1))!=1)return false;
    return true;
}
}
