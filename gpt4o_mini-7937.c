//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGE_SIZE 1024
#define CORRUPTION_INTENSITY 50

typedef struct {
    int width;
    int height;
    unsigned char pixel[MAX_IMAGE_SIZE][MAX_IMAGE_SIZE];
} Image;

void load_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "The world has fallen into darkness! Cannot load the image.\n");
        exit(EXIT_FAILURE);
    }

    char header[3];
    fscanf(file, "%s", header);
    if (strcmp(header, "P5") != 0) {
        fprintf(stderr, "This is not a PGM file! Only PGM files can be edited in the ruins.\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    fscanf(file, "%d %d", &img->width, &img->height);
    fgetc(file); // Read the newline character after the height

    fread(img->pixel, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
}

void save_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "The remnants of the old world are lost! Cannot save the image.\n");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "P5\n%d %d\n255\n", img->width, img->height);
    fwrite(img->pixel, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
}

void apply_survival_filter(Image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            unsigned char original = img->pixel[y][x];
            unsigned char corruption = (rand() % CORRUPTION_INTENSITY);

            // Apply corruption to the pixel
            img->pixel[y][x] = (original > corruption) ? (original - corruption) : 0;
        }
    }
}

void display_image_info(Image *img) {
    printf("Image dimensions: %dx%d\n", img->width, img->height);
    printf("Corruption has been applied to bring out the dystopian reality!\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: ./PostApocImageEditor <input.pgm> <output.pgm>\n");
        return EXIT_FAILURE;
    }

    Image img;
    load_image(argv[1], &img);
    display_image_info(&img);
    
    apply_survival_filter(&img);
    
    save_image(argv[2], &img);
    printf("The image has been saved. Remember, hope is as fragile as the pixels that survive.\n");

    return EXIT_SUCCESS;
}