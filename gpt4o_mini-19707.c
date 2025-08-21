//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdint.h>

#define WIDTH 800
#define HEIGHT 600
#define CHANNELS 3
#define WATERMARK "WATERMARK"

uint8_t image[HEIGHT][WIDTH][CHANNELS];
uint8_t watermarked_image[HEIGHT][WIDTH][CHANNELS];

typedef struct {
    int start_row;
    int end_row;
} ThreadData;

void *add_watermark(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int start_row = data->start_row;
    int end_row = data->end_row;

    for (int y = start_row; y < end_row; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Simple watermarking by changing RGB values slightly
            watermarked_image[y][x][0] = image[y][x][0] ^ (y % 256);    // R
            watermarked_image[y][x][1] = image[y][x][1] ^ (x % 256);    // G
            watermarked_image[y][x][2] = image[y][x][2] ^ (y + x % 256); // B
        }
    }
    return NULL;
}

void initialize_image() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x][0] = (uint8_t)(x % 256);  // R
            image[y][x][1] = (uint8_t)(y % 256);  // G
            image[y][x][2] = (uint8_t)((x + y) % 256); // B
        }
    }
}

void save_image(const char *filename, uint8_t img[HEIGHT][WIDTH][CHANNELS]) {
    FILE *file = fopen(filename, "wb");
    if (!file) return;
    
    // Writing a simple PPM header
    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(img, sizeof(uint8_t), HEIGHT * WIDTH * CHANNELS, file);
    fclose(file);
}

int main() {
    initialize_image();

    pthread_t threads[4];
    ThreadData thread_data[4];
    int rows_per_thread = HEIGHT / 4;

    for (int i = 0; i < 4; i++) {
        thread_data[i].start_row = i * rows_per_thread;
        thread_data[i].end_row = (i + 1) * rows_per_thread;
        if (i == 3) {
            thread_data[i].end_row = HEIGHT; // Handle remainder for last thread
        }
        pthread_create(&threads[i], NULL, add_watermark, &thread_data[i]);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    save_image("original.ppm", image);
    save_image("watermarked.ppm", watermarked_image);

    printf("Watermarking completed. Check original.ppm and watermarked.ppm\n");
    
    return 0;
}