//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECRET_MESSAGE "Wherefore art thou, Romeo?"

// Romeo's function to encode the secret message into Juliet's image
void romeoEncode(unsigned char *image, int width, int height, unsigned char *secretMessage)
{
    int i, j, k = 0;
    unsigned char mask = 0x01;

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            // Embed the secret message bit by bit into the least significant bit of each pixel
            image[i * width + j] &= ~mask;
            image[i * width + j] |= (secretMessage[k] & mask);
            mask <<= 1;
            if (mask == 0) {
                mask = 0x01;
                k++;
            }
        }
    }
}

// Juliet's function to decode the secret message from Romeo's image
void julietDecode(unsigned char *image, int width, int height, unsigned char *secretMessage)
{
    int i, j, k = 0;
    unsigned char mask = 0x01;

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            // Extract the secret message bit by bit from the least significant bit of each pixel
            secretMessage[k] &= ~mask;
            secretMessage[k] |= (image[i * width + j] & mask);
            mask <<= 1;
            if (mask == 0) {
                mask = 0x01;
                k++;
            }
        }
    }

    secretMessage[k] = '\0'; // Null-terminate the secret message
}

int main()
{
    // Romeo's image
    unsigned char romeoImage[1000][1000];

    // Juliet's secret message
    unsigned char julietSecretMessage[100];
    strcpy(julietSecretMessage, SECRET_MESSAGE);

    // Encode the secret message into Romeo's image
    romeoEncode(romeoImage, 1000, 1000, julietSecretMessage);

    // Decode the secret message from Romeo's image
    julietDecode(romeoImage, 1000, 1000, julietSecretMessage);

    // Juliet reveals the secret message
    printf("Juliet's secret message: \"%s\"\n", julietSecretMessage);

    return 0;
}