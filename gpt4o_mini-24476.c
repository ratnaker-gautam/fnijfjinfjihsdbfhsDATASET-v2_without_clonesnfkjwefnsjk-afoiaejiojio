//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdint.h>

#define WIDTH 256
#define HEIGHT 256
#define WATERMARK_SIZE 16

typedef struct {
    uint8_t image[HEIGHT][WIDTH];
    uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE];
    uint8_t output[HEIGHT][WIDTH];
    int start_row;
    int end_row;
} WatermarkData;

void* embed_watermark(void* arg) {
    WatermarkData* data = (WatermarkData*)arg;

    for (int i = data->start_row; i < data->end_row; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i < WATERMARK_SIZE && j < WATERMARK_SIZE) {
                // Embedding the watermark by modifying the least significant bit
                data->output[i][j] = (data->image[i][j] & ~1) | (data->watermark[i][j] & 1);
            } else {
                data->output[i][j] = data->image[i][j]; // Leave other pixels unchanged
            }
        }
    }
    return NULL;
}

void* extract_watermark(void* arg) {
    WatermarkData* data = (WatermarkData*)arg;
    uint8_t extracted[WATERMARK_SIZE][WATERMARK_SIZE];

    for (int i = data->start_row; i < data->end_row && i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WIDTH && j < WATERMARK_SIZE; j++) {
            extracted[i][j] = data->output[i][j] & 1; // Extracting the watermark
        }
    }

    printf("Extracted Watermark:\n");
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            printf("%d ", extracted[i][j]);
        }
        printf("\n");
    }

    return NULL;
}

int main() {
    WatermarkData data;
    pthread_t embed_thread, extract_thread;

    // Load an example grayscale image (for this example, we are filling it with random data)
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            data.image[i][j] = rand() % 256; // Simulating a grayscale image
        }
    }

    // Set a simple binary watermark pattern
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            data.watermark[i][j] = (i + j) % 2; // Simple checkerboard pattern
        }
    }

    // Prepare the threading data
    data.start_row = 0;
    data.end_row = HEIGHT;

    // Create a thread to embed watermark
    pthread_create(&embed_thread, NULL, embed_watermark, (void*)&data);
    pthread_join(embed_thread, NULL); // Wait for the embedding thread to finish

    // Create a thread to extract watermark
    pthread_create(&extract_thread, NULL, extract_watermark, (void*)&data);
    pthread_join(extract_thread, NULL); // Wait for the extraction thread to finish

    return 0;
}