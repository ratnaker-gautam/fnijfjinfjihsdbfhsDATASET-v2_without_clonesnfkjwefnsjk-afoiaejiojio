//MISTRAL-7B DATASET v1.0 Category: Digital Watermarking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct {
    uint8_t data[WIDTH * HEIGHT];
} image;

void generate_key(uint8_t *key, int length) {
    for (int i = 0; i < length; i++)
        key[i] = rand() % 256;
}

void watermark(image *image, const uint8_t *message, int message_length) {
    const float dpb = 0.5; // Density of Pixel Bit
    const float threshold = 128.5;
    int index = 0;

    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            if (index >= message_length) break;

            float p = ((float)image->data[row * WIDTH + col] + 0.5) / 256.0;
            if (abs(p - threshold) < dpb) {
                image->data[row * WIDTH + col] += (message[index] << 1);
                index++;
            }
        }
    }
}

void embed_watermark(const image *original, const uint8_t *message, int message_length) {
    image watermarked;
    memcpy(watermarked.data, original->data, WIDTH * HEIGHT);

    watermark(&watermarked, message, message_length);

    for (int i = 0; i < WIDTH * HEIGHT; i++)
        printf("%02x ", watermarked.data[i]);

    printf("\n");
}

int main() {
    srand(time(NULL));

    image original;

    // Load image data here
    // ...

    const int message_length = 25;
    uint8_t message[message_length];
    generate_key(message, message_length);

    embed_watermark(&original, message, message_length);

    return 0;
}