//MISTRAL-7B DATASET v1.0 Category: Image Steganography ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define PIXEL_SIZE 3
#define MAX_MESSAGE_LENGTH 100
#define THRESHOLD 128.0

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} RGB_Pixel;

void encode(const uint8_t *message, uint8_t *image, int width, int height) {
    int i, j, pixel_index, bit_index, bit_count = 0;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            pixel_index = (i * width + j) * PIXEL_SIZE;
            for (bit_index = 0; bit_index < PIXEL_SIZE * 3; bit_index++) {
                if (bit_count >= MAX_MESSAGE_LENGTH)
                    break;

                bool bit_value = (message[bit_count / 8] >> (bit_count % 8)) & 0x01;
                if (bit_value) {
                    if (image[pixel_index] < THRESHOLD)
                        image[pixel_index]++;
                    else
                        image[pixel_index]--;
                }
                bit_count++;
            }
        }
    }
}

void decode(const uint8_t *image, uint8_t *message, int width, int height) {
    int i, j, pixel_index, bit_index, bit_count = 0;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            pixel_index = (i * width + j) * PIXEL_SIZE;
            for (bit_index = 0; bit_index < PIXEL_SIZE * 3; bit_index++) {
                if (bit_count >= MAX_MESSAGE_LENGTH)
                    break;

                message[bit_count / 8] <<= (bit_count % 8 + 1);
                message[bit_count / 8] |= ((image[pixel_index] < THRESHOLD) ? 1 : 0) << (PIXEL_SIZE * 3 - bit_index - 1);
                bit_count++;
            }
        }
    }
}

int main() {
    uint8_t message[MAX_MESSAGE_LENGTH];
    uint8_t image[3 * 512 * 512];
    int width = 512, height = 512;
    int i;

    // Read message from standard input
    scanf("%s", (char *) message, MAX_MESSAGE_LENGTH);

    // Initialize image with random pixels
    for (i = 0; i < 3 * width * height; i++)
        image[i] = rand() % 256;

    // Encode message into image
    encode(message, image, width, height);

    // Decode message from image
    uint8_t decoded_message[MAX_MESSAGE_LENGTH];
    decode(image, decoded_message, width, height);

    // Print decoded message
    printf("Decoded message: %s\n", (char *) decoded_message);

    return 0;
}