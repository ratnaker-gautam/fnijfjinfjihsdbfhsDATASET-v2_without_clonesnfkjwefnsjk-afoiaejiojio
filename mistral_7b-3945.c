//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 32

unsigned char image[WIDTH * HEIGHT];

void generate_pixel(int x, int y) {
    unsigned char r, g, b;

    r = rand() % 256;
    g = rand() % 128 + 128;
    b = rand() % 128;

    image[(y * WIDTH) + x] = (unsigned char)(((r << 5) & 0xF8) |
                                               ((g >> 3) & 0x1C) |
                                               (b >> 5));
}

int main() {
    int i;
    srand(time(NULL));

    for (i = 0; i < WIDTH * HEIGHT; i++) {
        generate_pixel(i % WIDTH, i / WIDTH);
    }

    FILE *fp;
    fp = fopen("output.bmp", "wb");

    fputs("BM", fp); // Magic number
    fputc(2, fp); // File size - first two bytes
    fputc(0, fp);
    fputc(0, fp);
    fputc(0, fp); // File size - next four bytes
    fputc(0, fp);
    fputc(0, fp);
    fputc(54, fp); // Offset of pixel data

    fputc(WIDTH, fp);
    fputc(HEIGHT, fp);
    fputc(1, fp);
    fputc(24, fp);
    fputc(0, fp);
    fputc(0, fp);
    fputc(0, fp);
    fputc(0, fp);
    fputc(0, fp);
    fputc(0, fp);
    fputc(0, fp);
    fputc(0, fp);
    fputc(0, fp);
    fputc(0, fp);
    fputc(0, fp);

    fwrite(image, WIDTH * HEIGHT, 1, fp);

    fclose(fp);

    return 0;
}