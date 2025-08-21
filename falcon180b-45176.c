//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    char *data;
    int width;
    int height;
} Image;

void load_image(Image *image, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        exit(1);
    }

    fseek(fp, 0, SEEK_END);
    long filesize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    image->data = malloc(filesize);
    fread(image->data, filesize, 1, fp);
    fclose(fp);

    image->width = WIDTH;
    image->height = HEIGHT;
}

void print_ascii_art(const Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            int index = (y * image->width + x) * 3;
            int r = image->data[index] / 16;
            int g = image->data[index + 1] / 16;
            int b = image->data[index + 2] / 16;

            if (r == 0 && g == 0 && b == 0) {
                printf("  ");
            } else if (r == 0 && g == 0 && b!= 0) {
                printf("+");
            } else if (r == 0 && g!= 0 && b == 0) {
                printf("-");
            } else if (r == 0 && g!= 0 && b!= 0) {
                printf("*");
            } else if (r!= 0 && g == 0 && b == 0) {
                printf("=");
            } else if (r!= 0 && g == 0 && b!= 0) {
                printf(":");
            } else if (r!= 0 && g!= 0 && b == 0) {
                printf("'");
            } else if (r!= 0 && g!= 0 && b!= 0) {
                printf(".");
            }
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
        printf("Error: Cannot create file %s\n", argv[2]);
        exit(1);
    }

    print_ascii_art(&image);

    fclose(fp);

    return 0;
}