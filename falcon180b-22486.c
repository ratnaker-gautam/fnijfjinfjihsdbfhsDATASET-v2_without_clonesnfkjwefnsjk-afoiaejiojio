//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WATERMARK_SIZE 100
#define IMAGE_SIZE 500

int main() {
    int watermark[WATERMARK_SIZE][WATERMARK_SIZE];
    int image[IMAGE_SIZE][IMAGE_SIZE];
    int i, j, k;

    // Initialize watermark
    for(i=0; i<WATERMARK_SIZE; i++) {
        for(j=0; j<WATERMARK_SIZE; j++) {
            watermark[i][j] = rand() % 256;
        }
    }

    // Initialize image
    for(i=0; i<IMAGE_SIZE; i++) {
        for(j=0; j<IMAGE_SIZE; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Embed watermark into image
    for(i=0; i<IMAGE_SIZE; i++) {
        for(j=0; j<IMAGE_SIZE; j++) {
            for(k=0; k<WATERMARK_SIZE; k++) {
                if(i+k < IMAGE_SIZE && j+k < IMAGE_SIZE) {
                    image[i][j] += watermark[k][k];
                }
            }
        }
    }

    // Save image with watermark
    FILE *fp = fopen("watermarked_image.bmp", "wb");
    if(fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    for(i=0; i<IMAGE_SIZE; i++) {
        for(j=0; j<IMAGE_SIZE; j++) {
            fprintf(fp, "%d ", image[i][j]);
        }
    }

    fclose(fp);

    return 0;
}