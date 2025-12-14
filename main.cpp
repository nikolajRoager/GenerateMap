#include <iostream>
#include <vector>
#include <png.h>

#include "loadGrayscalePng.h"
#include "noiseGenerator.h"

int main() {
    std::cout << "Hello, World! let us make the final map" << std::endl;

    //The algorithm is as follows
    //0 todo Load watermap, heightmap, precipitation
    //1 todo add rivers to precipitation
    //
    //2 FOR EVERY PIXEL:
        //2.0 todo If in the ocean or a river, make it blue
        //2.1 todo Base color goes between green and brown based on precipitation
        //2.2 todo mountain top color goes between white and gray based on precipitation
        //2.3 todo base color then goes between that and gray and snow based on heightmap
        //2.4 todo We add fields on top, if not to dry and not to high


    std::cout<<"Loading watermap"<<std::endl;
    std::vector<unsigned char> watermapData;
    unsigned watermapWidth, watermapHeight;
    load_png_grayscale("watermap.png", watermapData,watermapWidth, watermapHeight);

    std::cout<<"Loading precipitation map"<<std::endl;
    std::vector<unsigned char> precipitationData;
    unsigned precipitationWidth, precipitationHeight;
    load_png_grayscale("precipitation.png", precipitationData,precipitationWidth, precipitationHeight);

    std::cout<<"Loading heightmap"<<std::endl;
    std::vector<unsigned char> heightmapData;
    unsigned heightmapWidth, heightmapHeight;
    load_png_grayscale("heightmap.png", heightmapData,heightmapWidth, heightmapHeight);


    std::cout<<"Loading river map"<<std::endl;
    std::vector<unsigned char> riverData;
    unsigned riverWidth, riverHeight;
    load_png_grayscale("riverDistance.png",riverData, riverWidth,riverHeight);


    std::cout<<"Loading small river map"<<std::endl;
    std::vector<unsigned char> smallRiverData;
    unsigned smallRiverWidth, smallRiverHeight;
    load_png_grayscale("riverDistanceSmall.png",smallRiverData, smallRiverWidth,smallRiverHeight);


    if (watermapWidth != heightmapWidth || watermapWidth != precipitationWidth || heightmapWidth != precipitationWidth ||
        watermapHeight != heightmapHeight || watermapHeight != precipitationHeight || heightmapHeight != precipitationHeight || riverWidth != heightmapWidth || riverHeight != heightmapHeight ||
        watermapWidth != smallRiverWidth || watermapHeight != smallRiverHeight
        ) {
        std::cout<<"Inconsistent width/height"<<std::endl;
        return 1;
    }

    //Now we might as well just call it width and height
    unsigned width = heightmapWidth;
    unsigned height = heightmapHeight;

    //This is the thing we will be saving to
    std::vector<unsigned char> data(width * height * 3);


    struct colorRampPoint {
        unsigned char red, green, blue;

        colorRampPoint(unsigned char r, unsigned char g, unsigned char b) {
            red = r;
            green = g;
            blue = b;
        }
    };

    std::vector<double> precipitationRampFactors = {/*0.0,*/0.07,1.0};
    std::vector<colorRampPoint> precipitationRampColors = {colorRampPoint(247,206,168),colorRampPoint(109,111,90),colorRampPoint(30,100,60)};

    std::vector<double> heightmapRampFactors = {/*0.0,*/0.5,1.0};
    std::vector<colorRampPoint> heightmapRampColors = {colorRampPoint(247,206,168)/*will be overwritten*/,colorRampPoint(190,190,162),colorRampPoint(230,230,230)};

    std::cout<<"Calculating map"<<std::endl;
    //Now it is time for the big loop over all pixels
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int i3Chan = (x + (y * width))*3;
            int i1Chan = (x + (y * width));

            if (watermapData[i1Chan]<128 || riverData[i1Chan] < 48 || smallRiverData[i1Chan] < 128) {
                //Ocean blue
                data[i3Chan+0]=30;
                data[i3Chan+1]=60;
                data[i3Chan+2]=90;

            }
            else {
                //First, a color ramp based on precipitation
                {
                    double fac = precipitationData[i1Chan] / 255.0;
                    if (riverData[i1Chan]<255) {
                        //If there is a river nearby, it may overpower the precipitation factor
                        double riverFac = 1.0-riverData[i1Chan]/255.0;
                        fac = std::max(riverFac/4.0,fac);
                    }

                    //Find the "lower" color of the ramp
                    int colorId = 0;
                    for (; colorId<precipitationRampFactors.size(); colorId++) {
                        if (precipitationRampFactors[colorId] > fac) {
                            break;
                        }
                    }

                    colorRampPoint& lower = precipitationRampColors[colorId];
                    colorRampPoint& higher = colorId+1>=precipitationRampColors.size() ? precipitationRampColors[colorId] : precipitationRampColors[colorId+1];

                    double facAbove = precipitationRampFactors[colorId];
                    double facBelow = colorId==0? 0.0 : precipitationRampFactors[colorId-1];

                    float facBetwixt = (fac-facBelow)/(facAbove-facBelow);

                    heightmapRampColors[0].red =lower.red*(1-facBetwixt)+higher.red*facBetwixt;
                    heightmapRampColors[0].green =lower.green*(1-facBetwixt)+higher.green*facBetwixt;
                    heightmapRampColors[0].blue =lower.blue*(1-facBetwixt)+higher.blue*facBetwixt;

                }
                {
                    double fac = heightmapData[i1Chan] / 255.0;
                    //Find the "lower" color of the ramp
                    int colorId = 0;
                    for (; colorId<heightmapRampFactors.size(); colorId++) {
                        if (heightmapRampFactors[colorId] > fac) {
                            break;
                        }
                    }

                    colorRampPoint& lower = heightmapRampColors[colorId];
                    colorRampPoint& higher = colorId+1>=heightmapRampColors.size() ? heightmapRampColors[colorId] : heightmapRampColors[colorId+1];

                    double facAbove =(colorId>=heightmapRampFactors.size())? 1.0 : heightmapRampFactors[colorId];
                    double facBelow = colorId==0? 0.0 : heightmapRampFactors[colorId-1];

                    float facBetwixt = (fac-facBelow)/(facAbove-facBelow);

                    data[i3Chan+0]=lower.red*(1-facBetwixt)+higher.red*facBetwixt;
                    data[i3Chan+1]=lower.green*(1-facBetwixt)+higher.green*facBetwixt;
                    data[i3Chan+2]=lower.blue*(1-facBetwixt)+higher.blue*facBetwixt;

                }
            }
        }
    }


    std::cout<<"Saving output"<<std::endl;

    //AI generated code to export png
    FILE* fp = fopen("output.png", "wb");
    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    png_infop info = png_create_info_struct(png);

    png_init_io(png, fp);

    png_set_IHDR(png, info, width, height, 8,
        PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE,
        PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);

    png_write_info(png, info);

    std::vector<png_bytep> rows(height);
    for (int y = 0; y < height; ++y)
        rows[y] = (png_bytep)&data[y * width * 3];

    png_write_image(png, rows.data());
    png_write_end(png, nullptr);

    fclose(fp);
    return 0;
}
