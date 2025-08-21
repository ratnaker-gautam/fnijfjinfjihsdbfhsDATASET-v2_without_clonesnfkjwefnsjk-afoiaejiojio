//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define MAX_CHAR_PER_LINE (MAX_WIDTH * 2 + 1)

typedef struct {
    char *data;
    int width;
    int height;
    int max_value;
} Image;

void load_image(Image *image, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Failed to open image file.\n");
        exit(1);
    }

    fseek(fp, 0, SEEK_END);
    int filesize = ftell(fp);
    rewind(fp);

    image->data = malloc(filesize);
    fread(image->data, filesize, 1, fp);
    fclose(fp);

    int header_size = *(int *)image->data;
    image->width = *(int *)(image->data + 4);
    image->height = *(int *)(image->data + 8);
    image->max_value = pow(2, *(int *)(image->data + 12)) - 1;
}

void free_image(Image *image) {
    free(image->data);
}

int get_pixel(Image *image, int x, int y) {
    int offset = (y * image->width + x) * 3;
    return (image->data[offset] << 16) | (image->data[offset + 1] << 8) | image->data[offset + 2];
}

void print_ascii_art(Image *image) {
    for (int y = 0; y < image->height; ++y) {
        for (int x = 0; x < image->width; ++x) {
            int value = get_pixel(image, x, y);
            int ascii_char = (int)(value * (double)MAX_CHAR_PER_LINE / image->max_value);

            printf("%c", 219 - ascii_char);
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc!= 3) {
        printf("Usage: %s <input_image> <output_ascii_art>\n", argv[0]);
        return 1;
    }

    Image image;
    load_image(&image, argv[1]);

    FILE *fp = fopen(argv[2], "w");
    if (fp == NULL) {
        printf("Error: Failed to open output file.\n");
        free_image(&image);
        return 1;
    }

    print_ascii_art(&image);

    fclose(fp);
    free_image(&image);

    return 0;
}