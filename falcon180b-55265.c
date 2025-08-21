//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define BLOCK_SIZE 8
#define NUM_BLOCKS (WIDTH / BLOCK_SIZE) * (HEIGHT / BLOCK_SIZE)

typedef struct {
    int x, y;
    char data;
    int hidden;
} block;

void init_image(block *image) {
    int i, j;
    for (i = 0; i < NUM_BLOCKS; i++) {
        image[i].x = i % NUM_BLOCKS;
        image[i].y = i / NUM_BLOCKS;
        image[i].data = rand() % 256;
        image[i].hidden = 0;
    }
}

void hide_data(block *image, char *data, int length) {
    int i, j, k;
    for (i = 0; i < length; i++) {
        for (j = 0; j < NUM_BLOCKS; j++) {
            if (!image[j].hidden) {
                image[j].hidden = 1;
                for (k = 0; k < BLOCK_SIZE; k++) {
                    if (data[i] & (1 << k)) {
                        image[j].data = (image[j].data + 1) % 256;
                    } else {
                        image[j].data = (image[j].data - 1 + 256) % 256;
                    }
                }
                break;
            }
        }
    }
}

void show_image(block *image) {
    int i, j;
    for (i = 0; i < NUM_BLOCKS; i++) {
        if (image[i].hidden) {
            printf("\033[1;31m");
            for (j = 0; j < BLOCK_SIZE; j++) {
                printf("\033[1;31m");
            }
            printf("\033[0m");
        } else {
            printf("\033[0m");
            for (j = 0; j < BLOCK_SIZE; j++) {
                printf("\033[1;31m");
            }
            printf("\033[0m");
        }
    }
}

int main() {
    srand(time(NULL));
    block image[NUM_BLOCKS];
    init_image(image);
    char *data = "Hello, world!";
    hide_data(image, data, strlen(data));
    show_image(image);
    return 0;
}