//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

void create_image(Image *img, int width, int height) {
    img->width = width;
    img->height = height;
    img->data = (unsigned char *)malloc(width * height * 3);
    if (img->data == NULL) {
        printf("Error: Failed to allocate memory for image data.\n");
        exit(1);
    }
    memset(img->data, 0, width * height * 3);
}

void destroy_image(Image *img) {
    free(img->data);
    img->data = NULL;
}

void set_pixel(Image *img, int x, int y, unsigned char r, unsigned char g, unsigned char b) {
    int offset = (y * img->width + x) * 3;
    img->data[offset] = r;
    img->data[offset + 1] = g;
    img->data[offset + 2] = b;
}

void save_image(Image *img, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Failed to open output file '%s'.\n", filename);
        exit(1);
    }
    fwrite(img->data, img->width * img->height * 3, 1, fp);
    fclose(fp);
}

int main() {
    Image img;
    create_image(&img, MAX_WIDTH, MAX_HEIGHT);

    for (int i = 0; i < MAX_WIDTH; i++) {
        for (int j = 0; j < MAX_HEIGHT; j++) {
            int r = rand() % 256;
            int g = rand() % 256;
            int b = rand() % 256;
            set_pixel(&img, i, j, r, g, b);
        }
    }

    save_image(&img, "random.png");

    return 0;
}