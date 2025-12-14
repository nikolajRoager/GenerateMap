//
// Created by nikolaj on 11/29/25.
//

#ifndef WORLEYDEMO_NOISEGENERATOR_H
#define WORLEYDEMO_NOISEGENERATOR_H
#include <functional>


class noiseGenerator {
public:

    noiseGenerator(double cw, double ch):cellWidth(cw),cellHeight(ch){}

    [[nodiscard]] double distanceToOrigin(double x, double y) const;

    void fields(double x, double y, unsigned char &r, unsigned char &g, unsigned char &b, std::function<bool(double,double)> fertility) const;
private:
    double cellWidth;
    double cellHeight;
};


#endif //WORLEYDEMO_NOISEGENERATOR_H