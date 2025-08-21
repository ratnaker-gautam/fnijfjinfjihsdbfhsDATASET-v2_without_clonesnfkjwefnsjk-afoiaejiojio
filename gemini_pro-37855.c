//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define BITS 3

unsigned char image[WIDTH*HEIGHT*BITS];
unsigned char message[1024];

void hide(void) {
    int i, j, k;
    unsigned char bit;

    for (i = 0; i < strlen(message); i++) {
        for (j = 0; j < 8; j++) {
            bit = (message[i] >> j) & 1;
            for (k = 0; k < BITS; k++) {
                image[i*WIDTH*BITS + j*WIDTH + k] &= ~(1 << bit);
                image[i*WIDTH*BITS + j*WIDTH + k] |= (bit << bit);
            }
        }
    }
}

void reveal(void) {
    int i, j, k;
    unsigned char bit;
    unsigned char byte = 0;

    for (i = 0; i < strlen(message); i++) {
        for (j = 0; j < 8; j++) {
            for (k = 0; k < BITS; k++) {
                bit = (image[i*WIDTH*BITS + j*WIDTH + k] >> bit) & 1;
                byte |= (bit << j);
            }
        }
        message[i] = byte;
        byte = 0;
    }
}

int main(void) {
    FILE *fp;

    fp = fopen("image.bmp", "rb");
    fread(image, sizeof(image), 1, fp);
    fclose(fp);

    strcpy(message, "Hello, world!");

    hide();

    fp = fopen("image.bmp", "wb");
    fwrite(image, sizeof(image), 1, fp);
    fclose(fp);

    reveal();

    printf("%s\n", message);

    return 0;
}