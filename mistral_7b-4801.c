//MISTRAL-7B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define BPP 3

typedef struct {
    unsigned char r, g, b;
} pixel;

void print_image(const char *title, const pixel *image) {
    int i;
    printf("%s:\n", title);
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        printf("(%d, %d) -> R:%d G:%d B:%d\n", i % WIDTH, i / WIDTH, image[i].r, image[i].g, image[i].b);
    }
}

void flip_horizontally(pixel *image) {
    int i;
    pixel tmp;
    for (i = 0; i < WIDTH * HEIGHT / 2; i++) {
        tmp = image[i];
        image[i] = image[WIDTH * HEIGHT - i - 1];
        image[WIDTH * HEIGHT - i - 1] = tmp;
    }
}

void change_brightness_contrast(pixel *image, double brightness, double contrast) {
    int i;
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        double r_adj = image[i].r + (image[i].r * brightness) + (contrast * pow(image[i].r, 2));
        double g_adj = image[i].g + (image[i].g * brightness) + (contrast * pow(image[i].g, 2));
        double b_adj = image[i].b + (image[i].b * brightness) + (contrast * pow(image[i].b, 2));
        if (r_adj > 255) r_adj = 255;
        if (g_adj > 255) g_adj = 255;
        if (b_adj > 255) b_adj = 255;
        image[i].r = r_adj < 0 ? 0 : (unsigned char) r_adj;
        image[i].g = g_adj < 0 ? 0 : (unsigned char) g_adj;
        image[i].b = b_adj < 0 ? 0 : (unsigned char) b_adj;
    }
}

int main() {
    int i;
    pixel image[WIDTH * HEIGHT];
    for (i = 0; i < WIDTH * HEIGHT; i++) {
        image[i].r = i % 3 > i % 2 ? 255 : 0;
        image[i].g = i % 5 > i % 4 ? 255 : 0;
        image[i].b = i % 7 > i % 6 ? 255 : 0;
    }

    print_image("Original Image", image);

    flip_horizontally(image);
    printf("Flipped Horizontally:\n");
    print_image("Flipped Image", image);

    change_brightness_contrast(image, 0.5, 1.5);
    printf("Brightness increased by 50% and Contrast increased by 150%:\n");
    print_image("Processed Image", image);

    return 0;
}