//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PIXELS (WIDTH * HEIGHT)

#define BG_COLOR 0xffffff
#define PIXEL_COLOR 0x000000

int main() {
    srand(time(NULL));
    int pixels[NUM_PIXELS];
    for (int i = 0; i < NUM_PIXELS; i++) {
        pixels[i] = BG_COLOR;
    }

    for (int i = 0; i < NUM_PIXELS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        pixels[i] = PIXEL_COLOR;
    }

    FILE* file = fopen("pixels.bmp", "wb");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    const char header[54] = {
        0x42, 0x4d, // 'BM'
        0x00, 0x00, 0x00, 0x00, // file size
        0x00, 0x00, 0x00, 0x00, // reserved
        0x36, 0x00, 0x00, 0x00, // header size
        WIDTH, 0x00, 0x00, 0x00, // width
        HEIGHT, 0x00, 0x00, 0x00, // height
        1, 0x00, 0x00, 0x00, // number of color planes
        8, 0x00, 0x00, 0x00, // bits per pixel
        0, 0x00, 0x00, 0x00, // compression method
        0, 0x00, 0x00, 0x00, // image size
        0x13, 0x00, 0x00, 0x00, // horizontal resolution
        0x13, 0x00, 0x00, 0x00, // vertical resolution
        0, 0x00, 0x00, 0x00, // number of colors
        0, 0x00, 0x00, 0x00 // important colors
    };

    fwrite(header, 1, sizeof(header), file);

    for (int i = 0; i < NUM_PIXELS; i++) {
        fputc(pixels[i], file);
    }

    fclose(file);

    return 0;
}