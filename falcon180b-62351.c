//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 256
#define HEIGHT 256

unsigned char image[HEIGHT][WIDTH];
unsigned char message[HEIGHT*WIDTH];
unsigned char key[HEIGHT*WIDTH];

void generate_key() {
    for (int i = 0; i < HEIGHT*WIDTH; i++) {
        key[i] = rand() % 256;
    }
}

void embed_message() {
    for (int i = 0; i < HEIGHT*WIDTH; i++) {
        message[i] = image[i / WIDTH][i % WIDTH] ^ key[i];
    }
}

void extract_message() {
    for (int i = 0; i < HEIGHT*WIDTH; i++) {
        image[i / WIDTH][i % WIDTH] = message[i] ^ key[i];
    }
}

int main() {
    srand(time(NULL));
    generate_key();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }
    embed_message();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
    extract_message();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
    return 0;
}