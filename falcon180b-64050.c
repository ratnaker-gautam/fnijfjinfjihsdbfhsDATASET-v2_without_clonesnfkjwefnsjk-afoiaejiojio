//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define W 256
#define H 256
#define N 8

int main(int argc, char **argv) {
    unsigned char image[W][H];
    unsigned char watermark[W][H];
    unsigned char marked[W][H];
    double alpha = 0.5;
    int i, j, k, l;

    // read image
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error reading image.\n");
        exit(1);
    }
    fread(image, sizeof(unsigned char), W*H, fp);
    fclose(fp);

    // read watermark
    fp = fopen("watermark.bmp", "rb");
    if (fp == NULL) {
        printf("Error reading watermark.\n");
        exit(1);
    }
    fread(watermark, sizeof(unsigned char), W*H, fp);
    fclose(fp);

    // embed watermark
    for (i = 0; i < W; i++) {
        for (j = 0; j < H; j++) {
            unsigned char p = image[i][j];
            unsigned char q = watermark[i][j];
            marked[i][j] = (int)((double)p * alpha + (double)q * (1 - alpha));
        }
    }

    // write marked image
    fp = fopen("marked.bmp", "wb");
    if (fp == NULL) {
        printf("Error writing marked image.\n");
        exit(1);
    }
    fwrite(marked, sizeof(unsigned char), W*H, fp);
    fclose(fp);

    return 0;
}