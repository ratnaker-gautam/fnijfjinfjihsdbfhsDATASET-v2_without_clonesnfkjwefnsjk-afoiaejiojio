//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_PIXELS 64
#define NUM_ROWS 8
#define NUM_COLS 8
#define MAX_VALUE 255
#define THRESHOLD 128

// Function to read image from file
void read_image(char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }
    fread(image, sizeof(unsigned char), NUM_PIXELS, fp);
    fclose(fp);
}

// Function to write image to file
void write_image(char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }
    fwrite(image, sizeof(unsigned char), NUM_PIXELS, fp);
    fclose(fp);
}

// Function to embed watermark in image
void embed_watermark(unsigned char *image, char *watermark) {
    int i, j, k, l;
    unsigned char pixel_value, watermark_value;

    // Convert watermark to binary
    for (i = 0; i < strlen(watermark); i++) {
        if (watermark[i] == '0') {
            watermark_value = 0;
        } else if (watermark[i] == '1') {
            watermark_value = 1;
        } else {
            printf("Error: Invalid character in watermark\n");
            exit(1);
        }
        for (j = 0; j < 8; j++) {
            if (watermark_value & (1 << j)) {
                image[(i * 8) + j] += THRESHOLD;
            } else {
                image[(i * 8) + j] -= THRESHOLD;
            }
        }
    }
}

// Function to extract watermark from image
char *extract_watermark(unsigned char *image) {
    int i, j, k, l;
    unsigned char pixel_value;
    char *watermark = malloc(strlen(image) / 8 + 1);

    // Extract watermark from image
    for (i = 0; i < NUM_PIXELS; i++) {
        if (image[i] >= THRESHOLD) {
            watermark[i / 8] = '1';
        } else {
            watermark[i / 8] = '0';
        }
    }
    watermark[strlen(image) / 8] = '\0';

    return watermark;
}

int main() {
    unsigned char image[NUM_PIXELS];
    char *watermark = "Linus Torvalds";

    // Read image from file
    read_image("image.bmp", image);

    // Embed watermark in image
    embed_watermark(image, watermark);

    // Write watermarked image to file
    write_image("watermarked_image.bmp", image);

    // Extract watermark from watermarked image
    char *extracted_watermark = extract_watermark(image);

    // Compare extracted watermark with original watermark
    if (strcmp(watermark, extracted_watermark) == 0) {
        printf("Watermark extracted successfully\n");
    } else {
        printf("Error: Watermark not extracted correctly\n");
    }

    return 0;
}