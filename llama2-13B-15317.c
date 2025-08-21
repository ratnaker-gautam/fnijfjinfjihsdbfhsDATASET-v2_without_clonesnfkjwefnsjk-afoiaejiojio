//LLAMA2-13B DATASET v1.0 Category: Image Classification system ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <GL/glut.h>

#define IMAGE_WIDTH 640
#define IMAGE_HEIGHT 480

typedef struct {
    int x;
    int y;
    int color;
} Pixel;

typedef struct {
    Pixel pixels[IMAGE_WIDTH * IMAGE_HEIGHT];
} Image;

void load_image(Image *image, char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    int pixels = 0;
    while (pixels < IMAGE_WIDTH * IMAGE_HEIGHT) {
        int color = fgetc(file);
        if (color == 255) {
            image->pixels[pixels].color = 255;
        } else {
            image->pixels[pixels].color = color;
        }
        pixels++;
    }

    fclose(file);
}

void draw_image(Image *image) {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, IMAGE_WIDTH, 0, IMAGE_HEIGHT, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    for (int y = 0; y < IMAGE_HEIGHT; y++) {
        for (int x = 0; x < IMAGE_WIDTH; x++) {
            Pixel pixel = image->pixels[y * IMAGE_WIDTH + x];
            glColor3ub(pixel.color, pixel.color, pixel.color);
            glRecti(x, y, x + 1, y + 1);
        }
    }

    glutSwapBuffers();
}

void classify_image(Image *image) {
    int classes[5] = {0, 0, 0, 0, 0};
    int color_counts[5] = {0, 0, 0, 0, 0};

    for (int y = 0; y < IMAGE_HEIGHT; y++) {
        for (int x = 0; x < IMAGE_WIDTH; x++) {
            Pixel pixel = image->pixels[y * IMAGE_WIDTH + x];
            if (pixel.color == 0) {
                classes[0]++;
            } else if (pixel.color == 255) {
                classes[1]++;
            } else {
                classes[2]++;
            }
            color_counts[pixel.color]++;
        }
    }

    for (int i = 0; i < 5; i++) {
        if (color_counts[i] > classes[i]) {
            classes[i] = color_counts[i];
        }
    }

    for (int i = 0; i < 5; i++) {
        printf("%d: %d\n", i, classes[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    Image image;
    load_image(&image, argv[1]);
    draw_image(&image);
    classify_image(&image);

    return 0;
}