//Falcon2-11B DATASET v1.0 Category: Image to ASCII art converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

int main() {
    // Read input image file
    FILE *fp = fopen("input.bmp", "rb");
    if (fp == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    // Read image header
    int width, height;
    unsigned char bpp, bpl, bpc;
    fread(&width, 1, sizeof(int), fp);
    fread(&height, 1, sizeof(int), fp);
    fread(&bpp, 1, sizeof(unsigned char), fp);
    fread(&bpl, 1, sizeof(unsigned char), fp);
    fread(&bpc, 1, sizeof(unsigned char), fp);

    // Read image pixels
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            unsigned char r, g, b;
            fread(&r, 1, sizeof(unsigned char), fp);
            fread(&g, 1, sizeof(unsigned char), fp);
            fread(&b, 1, sizeof(unsigned char), fp);

            // Convert RGB to grayscale
            int gray = (r * 0.299 + g * 0.587 + b * 0.114) / 255;

            // Print ASCII art pixel
            char *ascii = ".";
            if (gray > 127) {
                ascii = "*";
            }
            printf("%s", ascii);
        }
        printf("\n");
    }

    // Cleanup
    fclose(fp);
    return 0;
}