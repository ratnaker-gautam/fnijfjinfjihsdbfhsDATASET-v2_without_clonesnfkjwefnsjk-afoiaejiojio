//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define MESSAGE_LENGTH 100

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} Pixel;

Pixel image[IMAGE_WIDTH][IMAGE_HEIGHT];
char message[MESSAGE_LENGTH];

void read_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening image file");
        exit(EXIT_FAILURE);
    }

    fread(image, sizeof(Pixel), IMAGE_WIDTH * IMAGE_HEIGHT, file);
    fclose(file);
}

void write_image(const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Error opening image file");
        exit(EXIT_FAILURE);
    }

    fwrite(image, sizeof(Pixel), IMAGE_WIDTH * IMAGE_HEIGHT, file);
    fclose(file);
}

void read_message(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening message file");
        exit(EXIT_FAILURE);
    }

    fgets(message, MESSAGE_LENGTH, file);
    fclose(file);
}

void embed_message() {
    int bit_index = 0;
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            if (bit_index < MESSAGE_LENGTH) {
                int bit = (message[bit_index] >> (7 - bit_index)) & 1;
                image[i][j].red = (image[i][j].red & ~1) | bit;
                bit_index++;
            }
        }
    }
}

void extract_message() {
    int bit_index = 0;
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            if (bit_index < MESSAGE_LENGTH) {
                int bit = image[i][j].red & 1;
                message[bit_index] |= (bit << (7 - bit_index));
                bit_index++;
            }
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 4) {
        printf("Usage: %s <input image> <input message> <output image>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    read_image(argv[1]);
    read_message(argv[2]);
    embed_message();
    write_image(argv[3]);

    return 0;
}