//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLOR 255
#define PIXEL_SIZE 3

int main() {
    srand(time(NULL));
    int image[HEIGHT][WIDTH];
    int colors[MAX_COLOR];
    int num_colors = 0;

    for(int i = 0; i < MAX_COLOR; i++) {
        colors[i] = rand() % MAX_COLOR;
        num_colors++;
    }

    // Initialize image with random colors
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            image[i][j] = colors[rand() % num_colors];
        }
    }

    // Apply filters
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            int r = (image[i][j] >> 16) & 0xff;
            int g = (image[i][j] >> 8) & 0xff;
            int b = image[i][j] & 0xff;

            int avg = (r + g + b) / 3;

            if(avg < 128) {
                image[i][j] = 0;
            } else {
                image[i][j] = (avg << 16) | (avg << 8) | avg;
            }
        }
    }

    // Save image as PPM file
    FILE* fp = fopen("image.ppm", "wb");
    if(fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR);

    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            fprintf(fp, "%d ", image[i][j]);
        }
    }

    fclose(fp);

    return 0;
}