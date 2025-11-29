#include <iostream>
#include <vector>
#include <png.h>

#include "loadGrayscalePng.h"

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


    if (watermapWidth != heightmapWidth || watermapWidth != precipitationWidth || heightmapWidth != precipitationWidth ||
        watermapHeight != heightmapHeight || watermapHeight != precipitationHeight || heightmapHeight != precipitationHeight
        ) {
        std::cout<<"Inconsistent width/height"<<std::endl;
        return 1;
    }

    //Now we might as well just call it width and height
    unsigned width = heightmapWidth;
    unsigned height = heightmapHeight;

    //This is the thing we will be saving to
    std::vector<unsigned char> data(width * height * 3);

    //Now it is time for the big loop over all pixels
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int iDestination = (x + (y * width))*3;
            int iSource = (x + (y * width));

            if (watermapData[iSource]<128) {
                //Ocean blue
                data[iDestination+0]=30;
                data[iDestination+1]=60;
                data[iDestination+2]=90;
            }
            else {
                //Grass green
                data[iDestination+0]=30;
                data[iDestination+1]=90;
                data[iDestination+2]=60;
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
