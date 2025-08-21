//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 256
#define HEIGHT 256
#define MAX_VALUE 255
#define KEY_VALUE 42

typedef struct {
    int x, y;
} Point;

void init_image(int image[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }
}

void add_watermark(int image[WIDTH][HEIGHT], Point watermark_pos, int watermark_size, int watermark_value) {
    for (int i = 0; i < watermark_size; i++) {
        for (int j = 0; j < watermark_size; j++) {
            int x = watermark_pos.x + i - (watermark_size / 2);
            int y = watermark_pos.y + j - (watermark_size / 2);

            if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                image[x][y] += watermark_value;
            }
        }
    }
}

void save_image(int image[WIDTH][HEIGHT], char* filename) {
    FILE* fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fputc(image[i][j], fp);
        }
    }

    fclose(fp);
}

int main(int argc, char* argv[]) {
    srand(time(NULL));

    int image[WIDTH][HEIGHT];
    init_image(image);

    Point watermark_pos = {WIDTH / 2 - 10, HEIGHT / 2 - 10};
    int watermark_size = 20;
    int watermark_value = KEY_VALUE;

    add_watermark(image, watermark_pos, watermark_size, watermark_value);

    char* output_filename = "watermarked_image.bin";
    save_image(image, output_filename);

    printf("Watermarked image saved as %s\n", output_filename);

    return 0;
}