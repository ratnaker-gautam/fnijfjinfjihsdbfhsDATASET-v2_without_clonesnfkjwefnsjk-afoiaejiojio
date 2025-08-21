//Falcon2-11B DATASET v1.0 Category: Image Steganography ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BPP 3
#define PIXEL_SIZE 8
#define IMAGE_SIZE 1000

// Function to encode a message into an image
void encode(char* image, char* message, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        int index = i * BPP;
        for (int j = 0; j < BPP; j++) {
            char pixel = image[index + j];
            char message_pixel = message[i % strlen(message)];
            int diff = (int) pixel - (int) message_pixel;
            if (diff > 0) {
                image[index + j] = message_pixel;
            } else {
                image[index + j] = (char) (pixel + 1);
            }
        }
    }
}

// Function to decode a message from an image
void decode(char* image, char* message, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        int index = i * BPP;
        for (int j = 0; j < BPP; j++) {
            char pixel = image[index + j];
            char message_pixel = message[i % strlen(message)];
            int diff = (int) pixel - (int) message_pixel;
            if (diff > 0) {
                image[index + j] = (char) (pixel + 1);
            } else {
                image[index + j] = message_pixel;
            }
        }
    }
}

int main() {
    char image[IMAGE_SIZE];
    char message[50];
    char decoded_message[50];
    int width, height;

    // Generate a random image
    srand(time(NULL));
    for (int i = 0; i < IMAGE_SIZE; i++) {
        image[i] = (char) rand() % 255;
    }

    // Encode a message into the image
    width = IMAGE_SIZE / PIXEL_SIZE;
    height = IMAGE_SIZE / PIXEL_SIZE;
    strcpy(message, "Hello World");
    encode(image, message, width, height);

    // Decode the message from the image
    decode(image, decoded_message, width, height);
    printf("Original Message: %s\n", message);
    printf("Decoded Message: %s\n", decoded_message);

    return 0;
}