//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512

unsigned char image[WIDTH][HEIGHT];
unsigned char stego_image[WIDTH][HEIGHT];
unsigned char key[256];
int key_size;

void init_image() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            image[x][y] = rand() % 256;
        }
    }
}

void init_stego_image() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            stego_image[x][y] = rand() % 256;
        }
    }
}

void init_key() {
    for (int i = 0; i < 256; i++) {
        key[i] = rand() % 256;
    }
    key_size = rand() % 256;
}

void stego_encode(int x, int y, int message) {
    int pixel = stego_image[x][y];
    int bit = message & 1;
    int key_index = key_size % 256;
    int new_pixel = pixel ^ (key[key_index] ^ (bit << (7 - key_index)));
    stego_image[x][y] = new_pixel;
}

void stego_decode(int x, int y) {
    int pixel = stego_image[x][y];
    int bit = 0;
    for (int i = 0; i < key_size; i++) {
        int key_index = i % 256;
        int key_bit = (pixel >> (7 - key_index)) & 1;
        if (key[key_index] ^ key_bit == 0) {
            bit |= 1;
        }
    }
    printf("%d", bit);
}

int main() {
    srand(time(NULL));
    init_image();
    init_stego_image();
    init_key();

    int x, y;
    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            stego_encode(x, y, rand() % 256);
        }
    }

    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            stego_decode(x, y);
        }
    }

    return 0;
}