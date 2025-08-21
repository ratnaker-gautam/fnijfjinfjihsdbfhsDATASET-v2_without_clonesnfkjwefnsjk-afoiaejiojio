//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

// Define the color palette
unsigned char palette[MAX_COLORS][3] = {
    {0, 0, 0}, // Black
    {255, 0, 0}, // Red
    {0, 255, 0}, // Green
    {0, 0, 255}, // Blue
    {255, 255, 0}, // Yellow
    {255, 0, 255}, // Magenta
    {0, 255, 255}, // Cyan
    {255, 255, 255} // White
};

// Define the image data
unsigned char image[HEIGHT][WIDTH][3];

void init_image() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            image[y][x][0] = rand() % MAX_COLORS;
            image[y][x][1] = rand() % MAX_COLORS;
            image[y][x][2] = rand() % MAX_COLORS;
        }
    }
}

void save_image(const char* filename) {
    FILE* fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            fprintf(fp, "%d %d %d ", image[y][x][0], image[y][x][1], image[y][x][2]);
        }
    }

    fclose(fp);
}

int main() {
    init_image();
    save_image("image.png");

    return 0;
}