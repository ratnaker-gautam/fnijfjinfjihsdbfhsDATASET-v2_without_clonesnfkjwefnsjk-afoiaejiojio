//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WATERMARK_SIZE 64
#define BLOCK_SIZE 32

void generate_watermark(char* watermark, int watermark_size) {
    int i;
    for(i=0; i<watermark_size; i++) {
        watermark[i] = rand() % 26 + 'a';
    }
    watermark[watermark_size-1] = '\0';
}

void embed_watermark(char* host_image, char* watermark, int host_image_size) {
    int i, j, watermark_size = strlen(watermark);
    char* host_ptr = host_image;
    char* watermark_ptr = watermark;
    while(host_ptr < host_image + host_image_size) {
        if(*(host_ptr++) == '\n') {
            memcpy(host_ptr, watermark_ptr, watermark_size);
            host_ptr += watermark_size;
            watermark_ptr += watermark_size;
        }
        else {
            host_ptr++;
        }
    }
}

void extract_watermark(char* host_image, char* watermark, int host_image_size) {
    int i, j, watermark_size = strlen(watermark);
    char* host_ptr = host_image;
    char* watermark_ptr = watermark;
    while(host_ptr < host_image + host_image_size) {
        if(memcmp(host_ptr, watermark_ptr, watermark_size) == 0) {
            printf("Watermark found at position %d\n", host_ptr - host_image);
            break;
        }
        else if(*(host_ptr++) == '\n') {
            watermark_ptr += watermark_size;
        }
        else {
            host_ptr++;
        }
    }
}

int main() {
    char host_image[1024];
    char watermark[WATERMARK_SIZE];
    int host_image_size;

    generate_watermark(watermark, WATERMARK_SIZE);

    printf("Enter the host image (press enter after each line):\n");
    fgets(host_image, 1024, stdin);
    host_image_size = strlen(host_image);

    embed_watermark(host_image, watermark, host_image_size);

    printf("Watermarked image:\n%s", host_image);

    extract_watermark(host_image, watermark, host_image_size);

    return 0;
}