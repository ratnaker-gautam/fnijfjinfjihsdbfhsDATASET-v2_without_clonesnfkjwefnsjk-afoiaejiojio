//Falcon2-11B DATASET v1.0 Category: Image Editor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int width;
    int height;
    int color_depth;
    unsigned char *pixels;
} image;

void error_message(char *message) {
    printf("ERROR: %s\n", message);
    exit(1);
}

image create_image(int width, int height, int color_depth) {
    image new_image;

    new_image.width = width;
    new_image.height = height;
    new_image.color_depth = color_depth;

    new_image.pixels = malloc(width * height * color_depth);
    if (new_image.pixels == NULL) {
        error_message("Out of memory");
    }

    return new_image;
}

void free_image(image *image) {
    free(image->pixels);
}

void display_image(image *image) {
    int i, j;

    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            printf("%3d", image->pixels[i * image->width + j]);
        }
        printf("\n");
    }
}

void edit_image(image *image) {
    int i, j, k;
    unsigned char new_color;

    printf("Select pixel to edit: ");
    scanf("%d %d", &i, &j);

    new_color = getchar();

    for (k = 0; k < image->color_depth; k++) {
        image->pixels[i * image->width + j] = new_color | (k << 8);
    }
}

int main() {
    image image_1;
    image image_2;

    image_1 = create_image(100, 100, 8);
    display_image(&image_1);

    image_2 = create_image(200, 200, 8);
    display_image(&image_2);

    edit_image(&image_1);
    display_image(&image_1);

    free_image(&image_1);
    free_image(&image_2);

    return 0;
}