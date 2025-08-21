//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    unsigned char *data;
    int width;
    int height;
} Image;

Image load_image(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    Image image;
    fread(&image.width, sizeof(int), 1, file);
    fread(&image.height, sizeof(int), 1, file);
    image.data = malloc(image.width * image.height * 3);
    fread(image.data, image.width * image.height * 3, 1, file);
    fclose(file);

    return image;
}

void save_image(Image image, char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    fwrite(&image.width, sizeof(int), 1, file);
    fwrite(&image.height, sizeof(int), 1, file);
    fwrite(image.data, image.width * image.height * 3, 1, file);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input image> <output image>\n", argv[0]);
        exit(1);
    }

    Image image = load_image(argv[1]);

    // Apply some paranoia-inducing transformations

    for (int i = 0; i < image.width * image.height * 3; i++) {
        image.data[i] = 255 - image.data[i];
    }

    for (int i = 0; i < image.width * image.height; i++) {
        int r = image.data[3 * i + 0];
        int g = image.data[3 * i + 1];
        int b = image.data[3 * i + 2];

        image.data[3 * i + 0] = b;
        image.data[3 * i + 1] = g;
        image.data[3 * i + 2] = r;
    }

    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            int index = 3 * (i + j * image.width);
            int r = image.data[index + 0];
            int g = image.data[index + 1];
            int b = image.data[index + 2];

            image.data[index + 0] = r ^ g ^ b;
            image.data[index + 1] = g ^ b ^ r;
            image.data[index + 2] = b ^ r ^ g;
        }
    }

    for (int i = 0; i < image.width * image.height; i++) {
        int r = image.data[3 * i + 0];
        int g = image.data[3 * i + 1];
        int b = image.data[3 * i + 2];

        image.data[3 * i + 0] = r + (g & b);
        image.data[3 * i + 1] = g + (b & r);
        image.data[3 * i + 2] = b + (r & g);
    }

    save_image(image, argv[2]);

    return 0;
}