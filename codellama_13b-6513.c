//Code Llama-13B DATASET v1.0 Category: Image Editor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000
#define MAX_SIZE 1000000
#define MAX_NAME_SIZE 100

typedef struct {
    int width;
    int height;
    int size;
    char name[MAX_NAME_SIZE];
    unsigned char data[MAX_SIZE];
} Image;

void readImage(Image *image) {
    FILE *file;
    char name[MAX_NAME_SIZE];
    int width, height;
    unsigned char data[MAX_SIZE];

    printf("Enter the image name: ");
    fgets(name, MAX_NAME_SIZE, stdin);
    name[strcspn(name, "\n")] = 0;

    file = fopen(name, "rb");
    if (!file) {
        printf("Error opening file.\n");
        exit(1);
    }

    fread(&width, sizeof(int), 1, file);
    fread(&height, sizeof(int), 1, file);
    fread(data, sizeof(unsigned char), width * height, file);

    image->width = width;
    image->height = height;
    image->size = width * height;
    strcpy(image->name, name);
    memcpy(image->data, data, image->size);

    fclose(file);
}

void writeImage(Image *image) {
    FILE *file;
    char name[MAX_NAME_SIZE];
    int width, height;
    unsigned char data[MAX_SIZE];

    printf("Enter the image name: ");
    fgets(name, MAX_NAME_SIZE, stdin);
    name[strcspn(name, "\n")] = 0;

    file = fopen(name, "wb");
    if (!file) {
        printf("Error opening file.\n");
        exit(1);
    }

    width = image->width;
    height = image->height;
    memcpy(data, image->data, image->size);

    fwrite(&width, sizeof(int), 1, file);
    fwrite(&height, sizeof(int), 1, file);
    fwrite(data, sizeof(unsigned char), width * height, file);

    fclose(file);
}

void displayImage(Image *image) {
    int x, y;
    for (y = 0; y < image->height; y++) {
        for (x = 0; x < image->width; x++) {
            printf("%c", image->data[y * image->width + x]);
        }
        printf("\n");
    }
}

int main() {
    Image image;
    readImage(&image);
    displayImage(&image);
    writeImage(&image);
    return 0;
}