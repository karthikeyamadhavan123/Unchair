
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "ascii.h"

//Maps characters to brightness

static char MapCharacters(double b)
{
    if (b <= 25)
        return '@';
    if (b <= 50)
        return '#';
    if (b <= 75)
        return '8';
    if (b <= 100)
        return '&';
    if (b <= 125)
        return 'o';
    if (b <= 150)
        return ':';
    if (b <= 175)
        return '*';
    if (b <= 200)
        return '+';
    if (b <= 225)
        return '.';

    return ' ';
}

int RenderAsciiImage(const char *imagePath, int resize_width)
{
    int width, height, channels_in_file;

    unsigned char *image = stbi_load(
        imagePath,
        &width,
        &height,
        &channels_in_file,
        3);

    if (image == NULL)
    {
        printf("Error: Unable to load image.\n");
        return 0;
    }

    // Resize dimensions, preserving aspect ratio
    const int resize_height =
        (int)((double)height * resize_width / width * 0.5);

    const double scaleX = (double)width / resize_width;
    const double scaleY = (double)height / resize_height;

    // Three bytes per destination pixel (RGB)
    unsigned char *output_img =
        malloc((size_t)resize_width * resize_height * 3);

    if (output_img == NULL)
    {
        printf("Memory allocation failed.\n");
        stbi_image_free(image);
        return 0;
    }

    int index = 0;

    // Nearest-neighbour resizing
    for (int i = 0; i < resize_height; i++)
    {
        for (int j = 0; j < resize_width; j++)
        {
            int sourceX = (int)floor(j * scaleX);
            int sourceY = (int)floor(i * scaleY);

            int offset =
                (sourceY * width + sourceX) * 3;

            output_img[index] = image[offset];
            output_img[index + 1] = image[offset + 1];
            output_img[index + 2] = image[offset + 2];

            index += 3;
        }
    }

    // Convert resized RGB image into coloured ASCII
    for (int i = 0; i < resize_height; i++)
    {
        for (int j = 0; j < resize_width; j++)
        {
            int offset =
                (i * resize_width + j) * 3;

            unsigned int R = output_img[offset];
            unsigned int G = output_img[offset + 1];
            unsigned int B = output_img[offset + 2];

            double brightness =
                0.2126 * R + 0.7152 * G + 0.0722 * B;

            char ch = MapCharacters(brightness);

            printf("\033[38;2;%u;%u;%um%c",
                   R, G, B, ch);
        }

        printf("\033[0m\n");
    }

    free(output_img);
    stbi_image_free(image);

    return 1;
}
