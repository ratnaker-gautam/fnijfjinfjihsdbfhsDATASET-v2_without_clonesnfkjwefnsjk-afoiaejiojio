//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define WATERMARK_SIZE 512
#define IMAGE_SIZE 1024
#define BLOCK_SIZE 32
#define MAX_VALUE 255
#define WATERMARK_VALUE 10

unsigned char image[IMAGE_SIZE];
unsigned char watermark[WATERMARK_SIZE];
unsigned char block[BLOCK_SIZE];
unsigned char temp[IMAGE_SIZE];

void create_watermark() {
    int i, j;
    for(i=0; i<WATERMARK_SIZE; i++) {
        watermark[i] = WATERMARK_VALUE;
    }
}

void create_image() {
    int i, j;
    for(i=0; i<IMAGE_SIZE; i++) {
        image[i] = rand() % MAX_VALUE;
    }
}

void add_watermark() {
    int i, j;
    for(i=0; i<IMAGE_SIZE; i+=BLOCK_SIZE) {
        for(j=0; j<BLOCK_SIZE; j++) {
            temp[i+j] = image[i+j] + watermark[j];
            if(temp[i+j] > MAX_VALUE) {
                temp[i+j] = MAX_VALUE;
            }
        }
    }
    for(i=0; i<IMAGE_SIZE; i++) {
        image[i] = temp[i];
    }
}

void save_image(char *filename) {
    FILE *fp;
    fp = fopen(filename, "wb");
    if(fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    fwrite(image, sizeof(unsigned char), IMAGE_SIZE, fp);
    fclose(fp);
}

int main() {
    create_image();
    create_watermark();
    add_watermark();
    save_image("watermarked_image.bmp");
    return 0;
}