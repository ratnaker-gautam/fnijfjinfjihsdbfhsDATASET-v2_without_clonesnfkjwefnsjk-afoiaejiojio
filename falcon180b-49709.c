//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define LENGTH 1024
#define WIDTH 1024
#define KEY_LENGTH 64
#define KEY_VALUE "mysecretkey"

typedef struct {
    int x, y;
} Point;

typedef struct {
    char data[LENGTH * WIDTH];
    int watermark[LENGTH * WIDTH];
} Image;

void init_image(Image* image) {
    for (int i = 0; i < LENGTH; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image->data[i * WIDTH + j] = rand() % 256;
        }
    }
}

void apply_watermark(Image* image, char* key) {
    int key_index = 0;
    for (int i = 0; i < LENGTH; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = image->data[i * WIDTH + j];
            int key_value = key[key_index % KEY_LENGTH];
            value ^= key_value;
            image->watermark[i * WIDTH + j] = value;
            key_index++;
        }
    }
}

void save_image(Image* image, char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error: could not save image\n");
        exit(1);
    }
    fwrite(image->data, LENGTH * WIDTH, 1, file);
    fclose(file);
}

int main() {
    Image image;
    init_image(&image);

    char key[KEY_LENGTH];
    strcpy(key, KEY_VALUE);

    apply_watermark(&image, key);

    save_image(&image, "watermarked_image.bin");

    return 0;
}