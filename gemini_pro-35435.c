//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    unsigned char r, g, b;
} Color;

typedef struct {
    Color pixels[WIDTH][HEIGHT];
} Image;

Image *create_image(void) {
    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        return NULL;
    }
    memset(image->pixels, 0, sizeof(image->pixels));
    return image;
}

void destroy_image(Image *image) {
    free(image);
}

int main(void) {
    Image *image = create_image();
    if (image == NULL) {
        return EXIT_FAILURE;
    }

    // Draw a red square in the center of the image
    for (int y = 25; y < 75; y++) {
        for (int x = 25; x < 75; x++) {
            image->pixels[x][y].r = 255;
        }
    }

    // Draw a blue circle in the center of the image
    for (int y = 25; y < 75; y++) {
        for (int x = 25; x < 75; x++) {
            if ((x - 50) * (x - 50) + (y - 50) * (y - 50) < 25 * 25) {
                image->pixels[x][y].b = 255;
            }
        }
    }

    // Write the image to a PPM file
    FILE *fp = fopen("image.ppm", "wb");
    if (fp == NULL) {
        destroy_image(image);
        return EXIT_FAILURE;
    }
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(fp, "%d %d %d ", image->pixels[x][y].r, image->pixels[x][y].g, image->pixels[x][y].b);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);

    destroy_image(image);

    return EXIT_SUCCESS;
}