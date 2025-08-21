//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define IMAGE_WIDTH 256
#define IMAGE_HEIGHT 256
#define HIDDEN_MESSAGE_LENGTH 100

// Function to hide message in the image
void hide_message(unsigned char* image_data, unsigned char* message, int message_length) {
    int x, y;
    int message_index = 0;

    // Loop through each pixel in the image
    for (y = 0; y < IMAGE_HEIGHT; y++) {
        for (x = 0; x < IMAGE_WIDTH; x++) {
            // Get the current pixel value
            int pixel_value = image_data[y * IMAGE_WIDTH + x];

            // Hide the message in the least significant bits of the pixel value
            if (message_index < message_length) {
                int message_bit = message[message_index] & 0x01;
                pixel_value |= message_bit << 7;
                message_index++;
            }

            // Store the modified pixel value back in the image data
            image_data[y * IMAGE_WIDTH + x] = pixel_value;
        }
    }
}

// Function to extract hidden message from the image
void extract_message(unsigned char* image_data, unsigned char* message, int message_length) {
    int x, y;
    int message_index = 0;

    // Loop through each pixel in the image
    for (y = 0; y < IMAGE_HEIGHT; y++) {
        for (x = 0; x < IMAGE_WIDTH; x++) {
            // Get the current pixel value
            int pixel_value = image_data[y * IMAGE_WIDTH + x];

            // Extract the hidden message from the least significant bits of the pixel value
            if (message_index < message_length) {
                int message_bit = pixel_value >> 7;
                message[message_index] |= message_bit;
                message_index++;
            }
        }
    }
}

// Function to generate a random message
void generate_message(unsigned char* message, int message_length) {
    srand(time(NULL));

    // Fill the message with random characters
    for (int i = 0; i < message_length; i++) {
        message[i] = rand() % 256;
    }
}

int main() {
    unsigned char image_data[IMAGE_WIDTH * IMAGE_HEIGHT];
    unsigned char message[HIDDEN_MESSAGE_LENGTH];

    // Generate a random message
    generate_message(message, HIDDEN_MESSAGE_LENGTH);

    // Hide the message in the image
    hide_message(image_data, message, HIDDEN_MESSAGE_LENGTH);

    // Extract the hidden message from the image
    extract_message(image_data, message, HIDDEN_MESSAGE_LENGTH);

    // Print the original and extracted messages
    printf("Original message: ");
    for (int i = 0; i < HIDDEN_MESSAGE_LENGTH; i++) {
        printf("%d ", message[i]);
    }
    printf("\n");

    printf("Extracted message: ");
    for (int i = 0; i < HIDDEN_MESSAGE_LENGTH; i++) {
        printf("%d ", message[i]);
    }
    printf("\n");

    return 0;
}