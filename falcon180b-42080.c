//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255
#define BIT_DEPTH 8
#define DATA_SIZE (WIDTH * HEIGHT * BIT_DEPTH)

typedef struct {
    char filename[64];
    unsigned char data[DATA_SIZE];
} ImageData;

void read_image(ImageData *image, char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error reading file %s\n", filename);
        exit(1);
    }

    fseek(fp, 54, SEEK_SET); // skip header
    fread(image->data, 1, DATA_SIZE, fp);

    fclose(fp);
}

void write_image(ImageData *image, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error writing file %s\n", filename);
        exit(1);
    }

    fwrite(image->data, 1, DATA_SIZE, fp);

    fclose(fp);
}

void hide_data(ImageData *image, unsigned char *data, int size) {
    int i, j, k, index;
    for (i = 0; i < size; i++) {
        index = i * 3;
        image->data[index] += data[i];
        image->data[index + 1] += data[i];
        image->data[index + 2] += data[i];
    }
}

void extract_data(ImageData *image, unsigned char *data, int size) {
    int i, j, k, index;
    for (i = 0; i < size; i++) {
        index = i * 3;
        data[i] = image->data[index] - image->data[index + 1] - image->data[index + 2];
    }
}

int main() {
    ImageData image;
    char filename[64];
    unsigned char data[DATA_SIZE];

    printf("Enter the filename: ");
    scanf("%s", filename);

    read_image(&image, filename);

    printf("Enter the data to hide (hex format): ");
    scanf("%s", image.filename);

    hide_data(&image, data, strlen(image.filename) / 2);

    write_image(&image, "stego.bmp");

    printf("Data hidden successfully!\n");

    return 0;
}