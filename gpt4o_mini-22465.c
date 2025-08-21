//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    char pixel[HEIGHT][WIDTH];
} Image;

void createImage(Image *img) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            img->pixel[i][j] = (i + j) % 2 ? '.' : '#';
        }
    }
}

void printImage(Image *img) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(img->pixel[i][j]);
        }
        putchar('\n');
    }
}

void embedWatermark(Image *img, const char *watermark) {
    size_t wmLen = strlen(watermark);
    size_t idx = 0;

    for (int i = 0; i < HEIGHT && idx < wmLen; i++) {
        for (int j = 0; j < WIDTH && idx < wmLen; j++) {
            // Humble the watermark into the very fabric of the image
            if (img->pixel[i][j] == '#') {
                img->pixel[i][j] = watermark[idx];
                idx++;
            }
        }
    }
}

void extractWatermark(Image *img, char *watermark, size_t wmLen) {
    size_t idx = 0;

    for (int i = 0; i < HEIGHT && idx < wmLen; i++) {
        for (int j = 0; j < WIDTH && idx < wmLen; j++) {
            // Pluck the secrets hidden in the darkness
            if (img->pixel[i][j] != '#') {
                watermark[idx] = img->pixel[i][j];
                idx++;
            }
        }
    }
    watermark[idx] = '\0'; // Null-terminate the string
}

int main() {
    Image img;
    char watermark[100] = "Dream within a dream";
    char extracted[100];

    // Painting the canvas of truths
    createImage(&img);
    
    // Behold the art before us
    printf("Original Image:\n");
    printImage(&img);
    
    // The essence of a whisper embedded in the fibers of time
    embedWatermark(&img, watermark);
    
    // Witness the transformation unfold
    printf("\nImage with Watermark:\n");
    printImage(&img);
    
    // In the depths, we seek to unearth the spirit of the watermark
    extractWatermark(&img, extracted, strlen(watermark));
    
    // The echoes of dreams reclaiming the light
    printf("\nExtracted Watermark: %s\n", extracted);
    
    return 0;
}