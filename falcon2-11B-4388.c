//Falcon2-11B DATASET v1.0 Category: Image Editor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_IMAGE_SIZE 1000

typedef struct {
    int width;
    int height;
    int size;
    int* image;
} Image;

Image* createImage(int width, int height) {
    Image* img = (Image*)malloc(sizeof(Image));
    if (!img) {
        fprintf(stderr, "Error: Failed to allocate memory for image.\n");
        return NULL;
    }
    img->width = width;
    img->height = height;
    img->size = width * height;
    img->image = (int*)malloc(img->size * sizeof(int));
    if (!img->image) {
        fprintf(stderr, "Error: Failed to allocate memory for image pixels.\n");
        free(img);
        return NULL;
    }
    for (int i = 0; i < img->size; i++) {
        img->image[i] = rand() % 256;
    }
    return img;
}

void saveImage(Image* img, char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: Failed to open file for writing.\n");
        free(img);
        return;
    }
    fwrite(img->image, img->size * sizeof(int), 1, fp);
    fclose(fp);
    free(img);
}

int main() {
    Image* img = createImage(800, 600);
    if (!img) {
        return 1;
    }
    printf("Image created.\n");
    printf("Press's' to save image.\n");
    printf("Press any other key to exit.\n");
    while (1) {
        char c;
        scanf(" %c", &c);
        if (c =='s') {
            saveImage(img, "image.png");
            break;
        }
        int x, y;
        scanf("%d %d", &x, &y);
        if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
            img->image[x + y * img->width] = rand() % 256;
        }
        printf("Image updated.\n");
    }
    free(img);
    return 0;
}