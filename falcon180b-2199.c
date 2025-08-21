//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

#define NUM_COLORS 256

typedef struct pixel {
    int x;
    int y;
    int r;
    int g;
    int b;
} pixel_t;

pixel_t* create_image(int width, int height) {
    pixel_t* image = (pixel_t*)malloc(sizeof(pixel_t) * width * height);

    if (image == NULL) {
        printf("Error: Failed to allocate memory for image.\n");
        exit(1);
    }

    return image;
}

void set_pixel(pixel_t* image, int x, int y, int r, int g, int b) {
    int index = (y * WIDTH) + x;

    if (index >= 0 && index < WIDTH * HEIGHT) {
        image[index].r = r;
        image[index].g = g;
        image[index].b = b;
    }
}

void generate_art(pixel_t* image) {
    srand(time(NULL));

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int r = rand() % NUM_COLORS;
        int g = rand() % NUM_COLORS;
        int b = rand() % NUM_COLORS;

        set_pixel(image, i % WIDTH, i / WIDTH, r, g, b);
    }
}

void save_image(const char* filename, pixel_t* image) {
    FILE* file = fopen(filename, "wb");

    if (file == NULL) {
        printf("Error: Failed to open file '%s' for writing.\n", filename);
        exit(1);
    }

    fwrite(image, sizeof(pixel_t), WIDTH * HEIGHT, file);

    fclose(file);
}

int main() {
    pixel_t* image = create_image(WIDTH, HEIGHT);

    generate_art(image);

    save_image("art.png", image);

    free(image);

    return 0;
}