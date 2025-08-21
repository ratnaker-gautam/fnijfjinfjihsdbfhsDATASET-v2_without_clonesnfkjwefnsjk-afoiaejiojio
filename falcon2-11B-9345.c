//Falcon2-11B DATASET v1.0 Category: Digital Watermarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

int main()
{
    // Define the original image
    unsigned char original_image[1000][1000] = {0};

    // Define the watermark
    unsigned char watermark[1000][1000] = {0};

    // Define the threshold value
    int threshold = 0.5;

    // Define the watermarking factor
    float watermark_factor = 0.2;

    // Load the original image
    printf("Loading the original image...\n");
    fread(original_image, sizeof(unsigned char), 1000*1000, stdin);

    // Load the watermark
    printf("Loading the watermark...\n");
    fread(watermark, sizeof(unsigned char), 1000*1000, stdin);

    // Apply the watermarking algorithm
    printf("Applying the watermarking algorithm...\n");
    for(int y = 0; y < 1000; y++) {
        for(int x = 0; x < 1000; x++) {
            int sum = 0;
            for(int dy = -100; dy <= 100; dy++) {
                for(int dx = -100; dx <= 100; dx++) {
                    if(dy == 0 && dx == 0)
                        continue;
                    sum += original_image[y+dy][x+dx];
                }
            }
            if(sum > threshold) {
                original_image[y][x] += watermark[y][x] * watermark_factor;
            } else {
                original_image[y][x] = 0;
            }
        }
    }

    // Save the modified image
    printf("Saving the modified image...\n");
    fwrite(original_image, sizeof(unsigned char), 1000*1000, stdout);

    // Clean up
    printf("Cleaning up...\n");
    fclose(stdin);

    return 0;
}