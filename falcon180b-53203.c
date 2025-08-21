//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25
#define CHAR_SET ".:-=+*#@"

typedef struct {
    int x, y;
    bool is_set;
} pixel;

void print_ascii(pixel *pixels, int count) {
    for (int i = 0; i < count; i++) {
        printf("%c", CHAR_SET[pixels[i].y * WIDTH + pixels[i].x]);
    }
    printf("\n");
}

int main() {
    FILE *fp;
    unsigned char header[54];
    int width, height, channels;
    unsigned char *data;
    pixel *pixels;
    int count = 0;

    fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error opening image file.\n");
        exit(1);
    }

    fread(header, 1, 54, fp);

    width = *(int *)&header[18];
    height = *(int *)&header[22];
    channels = *(int *)&header[28];

    if (channels!= 3) {
        printf("Image must be 24-bit color.\n");
        exit(1);
    }

    data = malloc(width * height * 3);
    if (data == NULL) {
        printf("Error allocating memory.\n");
        exit(1);
    }

    fseek(fp, 54, SEEK_SET);
    fread(data, 1, width * height * 3, fp);

    pixels = malloc(sizeof(pixel) * width * height);
    if (pixels == NULL) {
        printf("Error allocating memory.\n");
        exit(1);
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = (y * width + x) * 3;
            int r = data[index];
            int g = data[index + 1];
            int b = data[index + 2];

            int avg = (r + g + b) / 3;

            if (avg < 128) {
                pixels[count].x = x;
                pixels[count].y = y;
                pixels[count].is_set = true;
                count++;
            }
        }
    }

    free(data);
    fclose(fp);

    print_ascii(pixels, count);

    free(pixels);

    return 0;
}