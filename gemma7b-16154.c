//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Pixel {
    int r, g, b, a;
} Pixel;

Pixel pixels[1024];

void convertImageToASCII(void) {
    for (int i = 0; i < 1024; i++) {
        pixels[i].r = pixels[i].g = pixels[i].b = pixels[i].a = 0;
    }

    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        return;
    }

    unsigned char header[54] = { 0 };
    fread(header, 1, 54, fp);

    int w, h, bpp;
    w = header[16] & 0xFF;
    h = header[17] & 0xFF;
    bpp = header[22] & 0xFF;

    int dataOffset = 54 + w * h * bpp;

    for (int i = dataOffset; i < dataOffset + w * h * 3; i++) {
        pixels[i].r = fgetc(fp);
        pixels[i].g = fgetc(fp);
        pixels[i].b = fgetc(fp);
    }

    fclose(fp);

    for (int i = 0; i < 1024; i++) {
        int avg = (pixels[i].r + pixels[i].g + pixels[i].b) / 3;
        if (avg < 128) {
            pixels[i].r = pixels[i].g = pixels[i].b = 0;
        } else {
            pixels[i].r = pixels[i].g = pixels[i].b = 255;
        }
    }

    int asciiImage[w * h];
    for (int i = 0; i < w * h; i++) {
        asciiImage[i] = pixels[i].r + pixels[i].g + pixels[i].b;
    }

    for (int i = 0; i < w * h; i++) {
        printf("%c ", asciiImage[i] / 2);
    }
    printf("\n");
}

int main(void) {
    convertImageToASCII();
    return 0;
}