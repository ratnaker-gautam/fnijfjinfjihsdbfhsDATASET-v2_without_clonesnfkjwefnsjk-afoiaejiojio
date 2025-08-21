//Falcon2-11B DATASET v1.0 Category: Image Editor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 800
#define MAX_HEIGHT 600

typedef struct {
    int width;
    int height;
    unsigned char* pixels;
} Image;

void init_image(Image* img, int width, int height) {
    img->width = width;
    img->height = height;
    img->pixels = malloc(width * height * sizeof(unsigned char));
    if (img->pixels == NULL) {
        fprintf(stderr, "Failed to allocate memory for pixels\n");
        exit(EXIT_FAILURE);
    }
}

void free_image(Image* img) {
    free(img->pixels);
}

void print_image(const Image* img) {
    int i, j;
    for (i = 0; i < img->height; i++) {
        for (j = 0; j < img->width; j++) {
            printf("%c", img->pixels[i * img->width + j]);
        }
        printf("\n");
    }
}

int main() {
    Image img;
    init_image(&img, MAX_WIDTH, MAX_HEIGHT);

    for (int i = 0; i < img.width * img.height; i++) {
        img.pixels[i] = i % 256;
    }

    print_image(&img);
    free_image(&img);

    return 0;
}