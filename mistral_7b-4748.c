//MISTRAL-7B DATASET v1.0 Category: Digital Watermarking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WATERMARK_MESSAGE "DONALD KNUTH IS AWESOME"
#define WATERMARK_FREQUENCY 0.2
#define WATERMARK_AMPLITUDE 50
#define IMAGE_SIZE 1024

typedef struct {
    unsigned char data[IMAGE_SIZE];
    int invisible;
} image;

void print_image(image img) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        printf("%3u", img.data[i]);
        if ((i + 1) % 16 == 0)
            printf("\n");
    }
    printf("\n");
}

image add_watermark(image img, const char *message, double frequency, double amplitude) {
    int len = strlen(message);
    for (int i = 0; i < IMAGE_SIZE; i++) {
        if (i % (int)(1.0 * IMAGE_SIZE / len * frequency) == 0) {
            double value = (double)img.data[i] / 255.0;
            value += amplitude * sin(2 * M_PI * i / len * frequency);
            img.data[i] = value * 255;
        }
        if (i == (len - 1) * (int)(1.0 * IMAGE_SIZE / len * frequency)) {
            for (int j = 0; j < len; j++) {
                if (i + j < IMAGE_SIZE) {
                    img.data[i + j] += amplitude;
                }
            }
        }
    }
    img.invisible = 1;
    return img;
}

int main() {
    image original;
    image watermarked;
    int i;

    // Generate random data for the image
    for (i = 0; i < IMAGE_SIZE; i++) {
        original.data[i] = rand() % 256;
    }

    // Add the watermark
    watermarked = add_watermark(original, WATERMARK_MESSAGE, WATERMARK_FREQUENCY, WATERMARK_AMPLITUDE);

    // Print the original image
    printf("Original image:\n");
    print_image(original);

    // Print the watermarked image
    printf("Watermarked image:\n");
    print_image(watermarked);

    return 0;
}