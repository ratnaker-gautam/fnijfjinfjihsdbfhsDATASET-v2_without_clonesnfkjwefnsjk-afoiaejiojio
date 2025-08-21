//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

// Function to hide data in an image
void hideData(unsigned char* image, int imageSize, unsigned char* data, int dataSize) {
    // Base case: data is too large to be hidden
    if (dataSize > imageSize - 4) {
        printf("Error: Data is too large to be hidden.\n");
        exit(1);
    }

    // Recursive case: hide data in the image
    int i = 0;
    while (i < dataSize) {
        image[i] ^= data[i];
        i++;
    }
}

// Function to extract hidden data from an image
unsigned char* extractData(unsigned char* image, int imageSize) {
    // Base case: no data is hidden in the image
    if (imageSize < 4) {
        printf("Error: No data is hidden in the image.\n");
        exit(1);
    }

    // Recursive case: extract data from the image
    unsigned char* data = malloc(imageSize - 4);
    int i = 0;
    while (i < imageSize - 4) {
        data[i] = image[i] ^ image[i + 1] ^ image[i + 2] ^ image[i + 3];
        i += 4;
    }
    return data;
}

int main() {
    // Example usage
    unsigned char image[] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0};
    int imageSize = sizeof(image);

    unsigned char data[] = "Hello, world!";
    int dataSize = strlen((char*)data);

    hideData(image, imageSize, data, dataSize);

    printf("Image with hidden data:\n");
    for (int i = 0; i < imageSize; i++) {
        printf("%02X ", image[i]);
    }
    printf("\n");

    unsigned char* extractedData = extractData(image, imageSize);
    printf("Extracted data: %s\n", (char*)extractedData);

    free(extractedData);
    return 0;
}