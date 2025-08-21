//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_WIDTH 100
#define IMAGE_HEIGHT 100

// Function to hide message in image
void hide_message(char* image_data, char* message) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(message); i++, j += 3) {
        image_data[j] = message[i] & 0xff;
        image_data[j + 1] = (message[i] >> 8) & 0xff;
        image_data[j + 2] = (message[i] >> 16) & 0xff;
    }
}

// Function to extract message from image
void extract_message(char* image_data, char* message) {
    int i, j, k;
    for (i = 0, j = 0; i < strlen(message); i++, j += 3) {
        message[i] = (image_data[j] << 16) | (image_data[j + 1] << 8) | image_data[j + 2];
    }
    message[i] = '\0';
}

int main() {
    char image_data[IMAGE_WIDTH * IMAGE_HEIGHT * 3]; // RGB image data
    char message[] = "The quick brown fox jumps over the lazy dog."; // Message to hide in image
    char extracted_message[strlen(message) + 1]; // Buffer to store extracted message

    // Initialize image data with random values
    for (int i = 0; i < IMAGE_WIDTH * IMAGE_HEIGHT * 3; i++) {
        image_data[i] = rand() % 256;
    }

    // Hide message in image
    hide_message(image_data, message);

    // Print image data as ASCII art
    printf("Image data:\n");
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            for (int k = 0; k < 3; k++) {
                printf("%d ", image_data[(i * IMAGE_HEIGHT + j) * 3 + k]);
            }
        }
        printf("\n");
    }

    // Extract message from image
    extract_message(image_data, extracted_message);

    // Print extracted message
    printf("\nExtracted message: %s\n", extracted_message);

    return 0;
}