//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: dynamic
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255

// Function to read image
void read_image(unsigned char image[WIDTH][HEIGHT]) {
    FILE *fp;
    fp = fopen("image.bmp", "rb");
    fseek(fp, 54, SEEK_SET);
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            fread(&image[i][j], 1, 1, fp);
        }
    }
    fclose(fp);
}

// Function to write watermarked image
void write_watermarked_image(unsigned char watermark[WIDTH][HEIGHT], unsigned char image[WIDTH][HEIGHT]) {
    FILE *fp;
    fp = fopen("watermarked_image.bmp", "wb");
    fwrite(&image[0][0], sizeof(unsigned char), WIDTH*HEIGHT, fp);
    fclose(fp);
}

// Function to add watermark
void add_watermark(unsigned char image[WIDTH][HEIGHT], unsigned char watermark[WIDTH][HEIGHT]) {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            if(image[i][j] > MAX_VALUE/2) {
                watermark[i][j] = 0;
            } else {
                watermark[i][j] = MAX_VALUE - image[i][j];
            }
        }
    }
}

// Function to embed watermark
void embed_watermark(unsigned char image[WIDTH][HEIGHT], unsigned char watermark[WIDTH][HEIGHT]) {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            image[i][j] = (image[i][j] + watermark[i][j]) % MAX_VALUE;
        }
    }
}

int main() {
    unsigned char image[WIDTH][HEIGHT];
    unsigned char watermark[WIDTH][HEIGHT];

    // Read image
    read_image(image);

    // Add watermark
    add_watermark(image, watermark);

    // Embed watermark
    embed_watermark(image, watermark);

    // Write watermarked image
    write_watermarked_image(image, watermark);

    return 0;
}