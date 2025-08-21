//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    uint8_t r, g, b;
} rgb;

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <image> <message>\n", argv[0]);
        return 1;
    }

    FILE *image = fopen(argv[1], "rb");
    if (!image) {
        fprintf(stderr, "Error: Could not open image file '%s'\n", argv[1]);
        return 1;
    }

    fseek(image, 0, SEEK_END);
    size_t image_size = ftell(image);
    fseek(image, 0, SEEK_SET);

    uint8_t *image_data = malloc(image_size);
    if (!image_data) {
        fprintf(stderr, "Error: Could not allocate memory for image data\n");
        fclose(image);
        return 1;
    }

    fread(image_data, 1, image_size, image);
    fclose(image);

    FILE *message = fopen(argv[2], "rb");
    if (!message) {
        fprintf(stderr, "Error: Could not open message file '%s'\n", argv[2]);
        free(image_data);
        return 1;
    }

    fseek(message, 0, SEEK_END);
    size_t message_size = ftell(message);
    fseek(message, 0, SEEK_SET);

    uint8_t *message_data = malloc(message_size);
    if (!message_data) {
        fprintf(stderr, "Error: Could not allocate memory for message data\n");
        fclose(message);
        free(image_data);
        return 1;
    }

    fread(message_data, 1, message_size, message);
    fclose(message);

    if (message_size > image_size) {
        fprintf(stderr, "Error: Message is too large for image\n");
        free(image_data);
        free(message_data);
        return 1;
    }

    for (size_t i = 0; i < message_size; i++) {
        for (size_t j = 0; j < 8; j++) {
            uint8_t bit = (message_data[i] >> j) & 1;
            image_data[i] &= ~(1 << j);
            image_data[i] |= (bit << j);
        }
    }

    image = fopen(argv[1], "wb");
    if (!image) {
        fprintf(stderr, "Error: Could not open image file '%s' for writing\n", argv[1]);
        free(image_data);
        free(message_data);
        return 1;
    }

    fwrite(image_data, 1, image_size, image);
    fclose(image);

    free(image_data);
    free(message_data);

    printf("Message successfully hidden in image\n");
    return 0;
}