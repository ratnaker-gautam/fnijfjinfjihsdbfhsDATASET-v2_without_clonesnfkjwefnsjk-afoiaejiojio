//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480

int main() {
    srand(time(NULL));
    unsigned char pixels[WIDTH * HEIGHT * 3];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int r = rand() % 256;
            int g = rand() % 256;
            int b = rand() % 256;

            if (rand() % 100 < 50) {
                r = 255;
                g = 0;
                b = 0;
            } else if (rand() % 100 < 50) {
                r = 0;
                g = 255;
                b = 0;
            } else if (rand() % 100 < 50) {
                r = 0;
                g = 0;
                b = 255;
            }

            int index = (y * WIDTH + x) * 3;
            pixels[index] = r;
            pixels[index + 1] = g;
            pixels[index + 2] = b;
        }
    }

    // Write the pixels to a BMP file
    FILE *fp = fopen("surreal.bmp", "wb");
    fprintf(fp, "BM");
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 14 + 40); // File size
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 14); // Offset to image data
    fprintf(fp, "%c%c%c%c", 0, 0, 40, 0); // DIB header size
    fprintf(fp, "%c%c%c%c", 0, 0, 0, WIDTH); // Width
    fprintf(fp, "%c%c%c%c", 0, 0, 0, HEIGHT); // Height
    fprintf(fp, "%c%c", 1, 0); // Number of planes
    fprintf(fp, "%c%c", 24, 0); // Bits per pixel
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0); // Compression
    fprintf(fp, "%c%c%c%c", 0, 0, 0, WIDTH * HEIGHT * 3); // Image size
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0); // X pixels per meter
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0); // Y pixels per meter
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0); // Number of colors
    fprintf(fp, "%c%c%c%c", 0, 0, 0, 0); // Number of important colors
    fwrite(pixels, WIDTH * HEIGHT * 3, 1, fp);
    fclose(fp);

    return 0;
}