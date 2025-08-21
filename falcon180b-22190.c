//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_SIZE 1024 //maximum size of image

//function to read image data from file
int read_image(unsigned char *image, int size) {
    FILE *fp;
    fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    fread(image, size, 1, fp);
    fclose(fp);
    return 0;
}

//function to write image data to file
int write_image(unsigned char *image, int size) {
    FILE *fp;
    fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    fwrite(image, size, 1, fp);
    fclose(fp);
    return 0;
}

//function to apply watermarking
int apply_watermark(unsigned char *image, int size, unsigned char *watermark, int watermark_size) {
    int i, j, k, l;
    unsigned char *watermarked_image = (unsigned char *)malloc(size * sizeof(unsigned char));
    memcpy(watermarked_image, image, size); //copy original image to watermarked_image
    int watermark_pos = rand() % (MAX_SIZE - watermark_size); //randomly choose position for watermark
    for (i = 0; i < watermark_size; i++) {
        if (i + watermark_pos >= MAX_SIZE) {
            i = MAX_SIZE - watermark_pos - 1;
        }
        watermarked_image[i + watermark_pos] ^= watermark[i]; //apply XOR operation to embed watermark
    }
    return watermarked_image;
}

//main function to test watermarking
int main() {
    unsigned char image[MAX_SIZE];
    unsigned char watermark[MAX_SIZE];
    int size, watermark_size;
    read_image(image, MAX_SIZE); //read image data from file
    size = MAX_SIZE;
    watermark_size = MAX_SIZE / 2; //half the size of image
    for (int i = 0; i < watermark_size; i++) {
        watermark[i] = rand() % 256; //generate random watermark data
    }
    unsigned char *watermarked_image = apply_watermark(image, size, watermark, watermark_size); //apply watermarking
    write_image(watermarked_image, size); //write watermarked image data to file
    printf("Watermarking completed successfully!\n");
    return 0;
}