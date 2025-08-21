//MISTRAL-7B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROW 512
#define MAX_COL 512

typedef struct {
    int width;
    int height;
    unsigned char data[MAX_ROW * MAX_COL];
} pgm_image;

void read_pgm(const char *filename, pgm_image *image) {
    FILE *file = fopen(filename, "rb");
    char magic_number[3];
    int width, height;

    fgets(magic_number, sizeof(magic_number), file);
    if (strcmp(magic_number, "P5\n") != 0) {
        fprintf(stderr, "Invalid file format.\n");
        exit(EXIT_FAILURE);
    }

    fscanf(file, "%d %d\n", &width, &height);

    image->width = width;
    image->height = height;

    fread(image->data, sizeof(unsigned char), width * height, file);
    fclose(file);
}

void write_pgm(const char *filename, const pgm_image *image) {
    FILE *file = fopen(filename, "wb");

    fprintf(file, "P5\n%d %d\n255\n", image->width, image->height);
    fwrite(image->data, sizeof(unsigned char), image->width * image->height, file);
    fclose(file);
}

void flip_image(pgm_image *image) {
    int i, j, temp;
    for (i = 0; i < image->height / 2; ++i) {
        for (j = 0; j < image->width; ++j) {
            temp = image->data[i * image->width + j];
            image->data[i * image->width + j] = image->data[(image->height - i - 1) * image->width + j];
            image->data[(image->height - i - 1) * image->width + j] = temp;
        }
    }
}

int main(int argc, char *argv[]) {
    pgm_image image;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_image>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    read_pgm(argv[1], &image);
    flip_image(&image);
    write_pgm("output.pgm", &image);

    return EXIT_SUCCESS;
}