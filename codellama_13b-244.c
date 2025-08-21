//Code Llama-13B DATASET v1.0 Category: Image Steganography ; Style: minimalist
/*
 * Image Steganography
 *
 * A simple example program in C to hide a message in an image.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256
#define MAX_MESSAGE_SIZE 256

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} Pixel;

typedef struct {
    Pixel pixels[IMAGE_WIDTH][IMAGE_HEIGHT];
} Image;

void hide_message(Image *image, char *message) {
    int i, j, k;
    for (i = 0; i < IMAGE_WIDTH; i++) {
        for (j = 0; j < IMAGE_HEIGHT; j++) {
            if (k < strlen(message)) {
                image->pixels[i][j].red = (unsigned char)message[k];
                k++;
            }
        }
    }
}

void extract_message(Image *image, char *message) {
    int i, j, k = 0;
    for (i = 0; i < IMAGE_WIDTH; i++) {
        for (j = 0; j < IMAGE_HEIGHT; j++) {
            if (image->pixels[i][j].red < 256) {
                message[k++] = (char)image->pixels[i][j].red;
            }
        }
    }
    message[k] = '\0';
}

int main() {
    Image image;
    char message[] = "This is a secret message";
    hide_message(&image, message);
    extract_message(&image, message);
    printf("Hidden message: %s\n", message);
    return 0;
}