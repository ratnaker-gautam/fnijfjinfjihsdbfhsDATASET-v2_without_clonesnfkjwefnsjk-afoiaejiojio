//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define IMAGE_SIZE (IMAGE_WIDTH * IMAGE_HEIGHT * 3)
#define MESSAGE_SIZE 1024

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} Pixel;

typedef struct {
    Pixel *pixels;
    int width;
    int height;
} Image;

Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }

    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        fclose(fp);
        return NULL;
    }

    image->width = IMAGE_WIDTH;
    image->height = IMAGE_HEIGHT;
    image->pixels = malloc(IMAGE_SIZE);
    if (image->pixels == NULL) {
        fclose(fp);
        free(image);
        return NULL;
    }

    fread(image->pixels, IMAGE_SIZE, 1, fp);
    fclose(fp);

    return image;
}

void save_image(const char *filename, Image *image) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        return;
    }

    fwrite(image->pixels, IMAGE_SIZE, 1, fp);
    fclose(fp);
}

void encode_message(Image *image, const char *message) {
    int message_length = strlen(message);
    if (message_length > MESSAGE_SIZE) {
        return;
    }

    int bit = 7;
    int pixel = 0;

    for (int i = 0; i < message_length; i++) {
        for (int j = 0; j < 8; j++) {
            uint8_t mask = 1 << bit;
            uint8_t value = (message[i] >> j) & 1;
            image->pixels[pixel].r = (image->pixels[pixel].r & ~mask) | (value << bit);
            bit--;
            if (bit < 0) {
                bit = 7;
                pixel++;
            }
        }
    }
}

char *decode_message(Image *image) {
    int bit = 7;
    int pixel = 0;

    char *message = malloc(MESSAGE_SIZE + 1);
    if (message == NULL) {
        return NULL;
    }

    int i = 0;
    while (bit >= 0) {
        uint8_t mask = 1 << bit;
        uint8_t value = (image->pixels[pixel].r & mask) >> bit;
        message[i] = (message[i] << 1) | value;
        bit--;
        if (bit < 0) {
            bit = 7;
            pixel++;
            i++;
        }
    }

    message[i] = '\0';

    return message;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_image> <output_image>\n", argv[0]);
        return 1;
    }

    Image *image = load_image(argv[1]);
    if (image == NULL) {
        printf("Error loading image: %s\n", argv[1]);
        return 1;
    }

    char *message = "Hello, world!";
    encode_message(image, message);

    save_image(argv[2], image);

    free(image->pixels);
    free(image);

    return 0;
}