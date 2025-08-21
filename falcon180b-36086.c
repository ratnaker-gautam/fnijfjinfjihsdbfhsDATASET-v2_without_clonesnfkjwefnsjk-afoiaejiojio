//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: peaceful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define WIDTH 512
#define HEIGHT 512
#define IMAGE_SIZE WIDTH*HEIGHT
#define BLOCK_SIZE 8
#define BLOCK_NUM (IMAGE_SIZE/BLOCK_SIZE)

void read_image(char* filename, unsigned char* image) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }
    fread(image, 1, IMAGE_SIZE, fp);
    fclose(fp);
}

void write_image(char* filename, unsigned char* image) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }
    fwrite(image, 1, IMAGE_SIZE, fp);
    fclose(fp);
}

void print_matrix(unsigned char* matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i*cols+j]);
        }
        printf("\n");
    }
}

void add_watermark(unsigned char* image, unsigned char* watermark) {
    for (int i = 0; i < HEIGHT; i += BLOCK_SIZE) {
        for (int j = 0; j < WIDTH; j += BLOCK_SIZE) {
            int block_index = i/BLOCK_SIZE * WIDTH/BLOCK_SIZE + j/BLOCK_SIZE;
            for (int k = 0; k < BLOCK_SIZE; k++) {
                for (int l = 0; l < BLOCK_SIZE; l++) {
                    int image_index = (i+k)*WIDTH+(j+l);
                    int watermark_index = block_index*BLOCK_SIZE*BLOCK_SIZE+(k*BLOCK_SIZE+l);
                    image[image_index] = (image[image_index] + watermark[watermark_index]) % 256;
                }
            }
        }
    }
}

int main() {
    unsigned char image[IMAGE_SIZE];
    read_image("image.bmp", image);

    unsigned char watermark[IMAGE_SIZE];
    memset(watermark, 128, IMAGE_SIZE); // Set watermark to a specific value

    add_watermark(image, watermark);

    write_image("watermarked_image.bmp", image);

    return 0;
}