//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdint.h>

#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256
#define WATERMARK_SIZE 32

uint8_t image[IMAGE_WIDTH][IMAGE_HEIGHT][3]; // RGB image
uint8_t watermark[WATERMARK_SIZE][WATERMARK_SIZE][3];  // Watermark
pthread_mutex_t lock;

void* embed_watermark(void* arg) {
    int start_row = *((int*)arg);
    int rows_per_thread = IMAGE_HEIGHT / 4;    
  
    for(int i = start_row; i < start_row + rows_per_thread; i++) {
        for(int j = 0; j < IMAGE_WIDTH; j++) {
            // Embed watermark using the average color method
            if (i < WATERMARK_SIZE && j < WATERMARK_SIZE) {
                pthread_mutex_lock(&lock);
                image[i][j][0] = (image[i][j][0] + watermark[i][j][0]) / 2;
                image[i][j][1] = (image[i][j][1] + watermark[i][j][1]) / 2;
                image[i][j][2] = (image[i][j][2] + watermark[i][j][2]) / 2;
                pthread_mutex_unlock(&lock);
            }
        }
    }
    pthread_exit(NULL);
}

void generate_image() {
    // Filling the image with random colors
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            image[i][j][0] = rand() % 256; // Red
            image[i][j][1] = rand() % 256; // Green
            image[i][j][2] = rand() % 256; // Blue
        }
    }
}

void generate_watermark() {
    // Create a simple watermark with a solid color pattern
    for (int i = 0; i < WATERMARK_SIZE; i++) {
        for (int j = 0; j < WATERMARK_SIZE; j++) {
            watermark[i][j][0] = 255; // Red
            watermark[i][j][1] = 0;   // Green
            watermark[i][j][2] = 0;   // Blue
        }
    }
}

int main() {
    pthread_t threads[4];
    int thread_ids[4];
    pthread_mutex_init(&lock, NULL);
    generate_image();
    generate_watermark();

    // Creating threads to embed watermark
    for (int i = 0; i < 4; i++) {
        thread_ids[i] = i * (IMAGE_HEIGHT / 4);
        pthread_create(&threads[i], NULL, embed_watermark, (void*)&thread_ids[i]);
    }
  
    // Waiting for threads to finish
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Outputing watermarked image
    FILE *fp = fopen("watermarked_image.ppm", "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    
    fprintf(fp, "P6\n%d %d\n255\n", IMAGE_WIDTH, IMAGE_HEIGHT);
    fwrite(image, sizeof(uint8_t), IMAGE_WIDTH * IMAGE_HEIGHT * 3, fp);
    fclose(fp);

    pthread_mutex_destroy(&lock);
    printf("Watermark embedded successfully in the image.\n");

    return 0;
}