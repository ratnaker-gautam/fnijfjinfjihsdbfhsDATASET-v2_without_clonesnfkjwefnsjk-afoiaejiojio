//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_WATERMARK_SIZE 512
#define MAX_IMAGE_SIZE 1024

typedef struct {
    char image[MAX_IMAGE_SIZE];
    char watermark[MAX_WATERMARK_SIZE];
} WatermarkData;

void *embed_watermark(void *arg) {
    WatermarkData *data = (WatermarkData *)arg;
    char *image = data->image;
    char *watermark = data->watermark;

    // Simple algorithm to embed watermark by altering bits
    for (int i = 0; i < strlen(watermark); i++) {
        if (i < MAX_IMAGE_SIZE) {
            image[i] = (image[i] & 0xFE) | ((watermark[i] & 0x01) << 0);
        }
    }

    printf("Watermark embedded successfully.\n");
    return NULL;
}

void *extract_watermark(void *arg) {
    WatermarkData *data = (WatermarkData *)arg;
    char *image = data->image;
    char extracted_watermark[MAX_WATERMARK_SIZE] = {0};

    // Simple algorithm to extract watermark
    for (int i = 0; i < MAX_WATERMARK_SIZE; i++) {
        extracted_watermark[i] = (image[i] & 0x01);
    }

    printf("Extracted Watermark: ");
    for (int i = 0; i < strlen(data->watermark); i++) {
        printf("%c", extracted_watermark[i]);
    }
    printf("\n");

    return NULL;
}

int main() {
    WatermarkData data;
    pthread_t embed_thread, extract_thread;

    // Initialize example image and watermark
    snprintf(data.image, sizeof(data.image), "This is a test image. Please do not modify.");
    snprintf(data.watermark, sizeof(data.watermark), "WATER");

    printf("Original Image: %s\n", data.image);
    printf("Watermark: %s\n", data.watermark);
    
    // Start embedding the watermark
    pthread_create(&embed_thread, NULL, embed_watermark, (void *)&data);
    pthread_join(embed_thread, NULL);

    // Start extracting the watermark
    pthread_create(&extract_thread, NULL, extract_watermark, (void *)&data);
    pthread_join(extract_thread, NULL);

    return 0;
}