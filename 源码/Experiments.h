#pragma once
#include "Plot.h"
#include <QStringList>

namespace lab {
enum Kind { Codes, Huffman, Fec, Dpsk, Qam, Eye };
struct Input {
    dsp::Config cfg;
    QString id, source;
    double db;
    int seed, delay;
};
struct Output {
    QString title, summary, x, y;
    QVector<Curve> curves;
    QStringList headers;
    QVector<QStringList> rows;
};
Output run(Kind kind,const Input& input);
bool verify();
}
