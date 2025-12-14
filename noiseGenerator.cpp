//
// Created by nikolaj on 11/29/25.
//

#include "noiseGenerator.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>

double fract(double x) {
    return x - std::floor(x);
}

//Pseudo random
std::pair<double,double> rand(double u, double v) {
    return
    std::make_pair<double,double>(
        fract(sin(u*127.1+v*311.7) * 43758.5453),
        fract(sin(u*269.5+v*183.3) * 43758.5453)
        );
}

///Hash based random index based on integer indices
int randIndex(int a, int b, int max) {
    uint32_t x = a * 0x9e3779b9;
    x ^= b + 0x85ebca6b + (x << 6) + (x >> 2);
    return x%max;
}

double noiseGenerator::distanceToOrigin(double x, double y) const {
    double maxDistance = std::sqrt(std::pow(cellWidth,2)+std::pow(cellHeight,2));
    int cellX = x/cellWidth;
    int cellY = y/cellHeight;

    double u = std::fmod(x,cellWidth);
    double v = std::fmod(y,cellHeight);



    //Start with the largest realistic distance (two points in opposite corners)
    double distance = 2*maxDistance;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            auto point = rand(cellX+dx,cellY+dy);
            point.first*=cellWidth;
            point.second*=cellHeight;

            double thisDistance =std::sqrt(std::pow(u-dx*cellWidth-point.first,2)+std::pow(v-dy*cellHeight-point.second,2));

            distance = std::min(distance, thisDistance);
        }
    }
    return 255.f*distance/maxDistance;
}


void noiseGenerator::fields(double x, double y, unsigned char &r, unsigned char &g, unsigned char &b, std::function<bool(double,double)> fertility) const {

    double maxDistance = std::sqrt(std::pow(cellWidth,2)+std::pow(cellHeight,2));
    int cellX = x/cellWidth;
    int cellY = y/cellHeight;

    double u = std::fmod(x,cellWidth);
    double v = std::fmod(y,cellHeight);



    //Start with the largest realistic distance (two points in opposite corners)
    double distance = 2*maxDistance;
    int colorId = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            auto point = rand(cellX+dx,cellY+dy);
            point.first*=cellWidth;
            point.second*=cellHeight;

            double thisDistance =std::sqrt(std::pow(u-dx*cellWidth-point.first,2)+std::pow(v-dy*cellHeight-point.second,2));

            if (thisDistance<distance) {
                distance = thisDistance;

                //Return an id pointing to the colour of a type of field if the center has fertility
                if (fertility(point.first+dx*cellWidth+cellX*cellWidth,cellY*cellHeight+point.second+dy*cellHeight))
                    colorId = 1+randIndex(cellX+dx,cellY+dy,5);
                else//Otherwise return this, which will be skipped (k
                    colorId=0;
            }
        }
    }

    switch (colorId) {
        default:
        case 0:
            //Do nothing if infertile
        break;
        case 1:
            r=28;
            g=71;
            b=54;
        break;
        case 2:
            r=67;
            g=58;
            b=57;
            break;
        case 3:
            r=40;
            g=63;
            b=53;
        break;
        case 4:
            r=101;
            g=118;
            b=100;
        break;
        case 5:
            r=10;
            g=30;
            b=10;
            break;
    }
}
