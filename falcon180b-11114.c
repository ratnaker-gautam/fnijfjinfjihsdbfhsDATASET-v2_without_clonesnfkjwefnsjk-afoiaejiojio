//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255
#define BLOCK_SIZE 8
#define NUM_BLOCKS (WIDTH/BLOCK_SIZE) * (HEIGHT/BLOCK_SIZE)

typedef struct {
    int x, y;
    int value;
} block_t;

void generate_random_blocks(block_t blocks[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BLOCKS; i++) {
        blocks[i].x = rand() % WIDTH / BLOCK_SIZE;
        blocks[i].y = rand() % HEIGHT / BLOCK_SIZE;
        blocks[i].value = rand() % MAX_VALUE;
    }
}

void apply_watermark(block_t blocks[], int watermark[]) {
    for (int i = 0; i < NUM_BLOCKS; i++) {
        int x = blocks[i].x * BLOCK_SIZE;
        int y = blocks[i].y * BLOCK_SIZE;
        for (int j = 0; j < BLOCK_SIZE; j++) {
            for (int k = 0; k < BLOCK_SIZE; k++) {
                int index = (y + k) * WIDTH + x + j;
                int value = blocks[i].value + watermark[index % WIDTH];
                if (value > MAX_VALUE) {
                    value = MAX_VALUE;
                }
                blocks[i].value = value;
            }
        }
    }
}

void save_image(block_t blocks[], char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", filename);
        exit(1);
    }
    for (int i = 0; i < NUM_BLOCKS; i++) {
        fwrite(&blocks[i].value, sizeof(int), 1, fp);
    }
    fclose(fp);
}

int main() {
    block_t blocks[NUM_BLOCKS];
    generate_random_blocks(blocks);
    int watermark[WIDTH];
    for (int i = 0; i < WIDTH; i++) {
        watermark[i] = rand() % MAX_VALUE;
    }
    apply_watermark(blocks, watermark);
    save_image(blocks, "watermarked_image.bin");
    return 0;
}