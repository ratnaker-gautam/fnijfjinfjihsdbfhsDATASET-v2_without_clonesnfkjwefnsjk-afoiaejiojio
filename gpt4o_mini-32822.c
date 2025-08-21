//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <stdint.h>

#define WIDTH 100
#define HEIGHT 100
#define WATERMARK "WATERMARK"
#define WATERMARK_SIZE 10

typedef struct {
    uint8_t image[WIDTH][HEIGHT];
    char watermark[WATERMARK_SIZE];
} ImageData;

void *embed_watermark(void *arg) {
    ImageData *data = (ImageData *)arg;

    // Embed the watermark in every 10th pixel
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        int x = (i + 1) * 10;
        int y = 50; // Place watermark in the middle row
        if (x < WIDTH) {
            data->image[x][y] = data->watermark[i];
        }
    }

    return NULL;
}

void *extract_watermark(void *arg) {
    ImageData *data = (ImageData *)arg;
    char extracted[WATERMARK_SIZE + 1];
    memset(extracted, 0, sizeof(extracted));

    // Extract the watermark from every 10th pixel
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        int x = (i + 1) * 10;
        int y = 50; // Same middle row
        if (x < WIDTH) {
            extracted[i] = data->image[x][y];
        }
    }

    printf("Extracted Watermark: %s\n", extracted);
    return NULL;
}

void initialize_image(ImageData *data) {
    // Initialize the image with random values
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            data->image[i][j] = rand() % 256; // Random pixel values
        }
    }
    strncpy(data->watermark, WATERMARK, WATERMARK_SIZE);
}

int main() {
    ImageData data;
    initialize_image(&data);

    pthread_t embed_thread, extract_thread;

    // Create a thread to embed the watermark
    pthread_create(&embed_thread, NULL, embed_watermark, (void *)&data);

    // Create a thread to extract the watermark
    pthread_create(&extract_thread, NULL, extract_watermark, (void *)&data);

    // Wait for both threads to finish
    pthread_join(embed_thread, NULL);
    pthread_join(extract_thread, NULL);

    return 0;
}