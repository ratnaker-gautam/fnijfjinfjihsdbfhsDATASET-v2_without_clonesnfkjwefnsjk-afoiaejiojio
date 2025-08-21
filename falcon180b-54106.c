//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

// Function to hide data in the image
void hide_data(char* image, char* data) {
    int i, j, k;
    int data_size = strlen(data);
    int image_size = WIDTH * HEIGHT;

    // Convert image to grayscale
    for (i = 0; i < image_size; i++) {
        image[i] = (image[i] + data[i % data_size]) % 256;
    }
}

// Function to extract hidden data from the image
char* extract_data(char* image) {
    int i, j, k;
    int data_size = WIDTH * HEIGHT;
    char* data = (char*) malloc(data_size + 1);

    // Extract hidden data from image
    for (i = 0; i < data_size; i++) {
        data[i] = image[i] - (i % WIDTH);
    }

    data[data_size] = '\0';
    return data;
}

int main() {
    // Initialize image with random pixels
    char image[WIDTH * HEIGHT];
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = rand() % 256;
    }

    // Hide data in the image
    char* data = "The quick brown fox jumps over the lazy dog. ";
    hide_data(image, data);

    // Extract hidden data from the image
    char* extracted_data = extract_data(image);

    // Print original and extracted data
    printf("Original data: %s\n", data);
    printf("Extracted data: %s\n", extracted_data);

    return 0;
}