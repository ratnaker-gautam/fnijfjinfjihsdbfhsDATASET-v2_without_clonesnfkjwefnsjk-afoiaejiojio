//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// A super secret key to embed our watermark
#define WATERMARK 0x5a5a5a5a

// Embedding the watermark into the least significant bits of a pixel
void embed_watermark(uint8_t* pixel, uint8_t watermark) {
    *pixel = (*pixel & 0xf0) | (watermark & 0x0f);
}

// Extracting the watermark from the least significant bits of a pixel
uint8_t extract_watermark(uint8_t pixel) {
    return pixel & 0x0f;
}

// Hiding our watermark in an image
void hide_watermark(uint8_t* image, int width, int height, uint8_t watermark) {
    for (int i = 0; i < width * height; i++) {
        embed_watermark(&image[i], watermark);
    }
}

// Searching for our watermark in an image
int find_watermark(uint8_t* image, int width, int height, uint8_t watermark) {
    for (int i = 0; i < width * height; i++) {
        if (extract_watermark(image[i]) == watermark) {
            return 1;
        }
    }
    return 0;
}

// I'm so excited to see our watermark!
void reveal_watermark(uint8_t* image, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        printf("%02x ", extract_watermark(image[i]));
    }
    printf("\n");
}

int main() {
    // Let's play hide-and-seek with our watermark!
    uint8_t image[] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
                        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};
    int width = 4;
    int height = 2;

    printf("Hiding the watermark...\n");
    hide_watermark(image, width, height, WATERMARK);

    printf("Looking for the watermark...\n");
    if (find_watermark(image, width, height, WATERMARK)) {
        printf("Found it! Prepare to be amazed!\n");
        reveal_watermark(image, width, height);
    } else {
        printf("Oops, no watermark here! Try hiding it first!");
    }

    return 0;
}