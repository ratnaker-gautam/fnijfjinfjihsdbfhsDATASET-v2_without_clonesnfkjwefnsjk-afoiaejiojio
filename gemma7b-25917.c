//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

int main() {

    // Secret message to be embedded
    char secret_message[] = "Hello, world!";

    // Image file to be used for embedding
    char image_file[] = "image.jpg";

    // Open the image file
    FILE* image_file_ptr = fopen(image_file, "rb");

    // Check if the file is open
    if (image_file_ptr == NULL) {
        printf("Error opening image file.\n");
        return 1;
    }

    // Get the image file size
    int image_size = getImageSize(image_file_ptr);

    // Calculate the number of pixels that can be used for embedding
    int num_pixels = image_size / 8;

    // Embed the secret message into the image file
    embedSecretMessage(image_file_ptr, secret_message, num_pixels);

    // Close the image file
    fclose(image_file_ptr);

    // Print the secret message
    printf("Secret message embedded: %s\n", secret_message);

    return 0;
}

// Function to get the image file size
int getImageSize(FILE* image_file_ptr) {
    fseek(image_file_ptr, 0L, SEEK_END);
    int image_size = ftell(image_file_ptr);
    return image_size;
}

// Function to embed the secret message into the image file
void embedSecretMessage(FILE* image_file_ptr, char* secret_message, int num_pixels) {
    // Calculate the number of bytes that can be used for the secret message
    int num_bytes = num_pixels * 8;

    // Allocate memory for the secret message
    char* embedded_message = (char*)malloc(num_bytes);

    // Copy the secret message into the embedded message
    memcpy(embedded_message, secret_message, num_bytes);

    // Embed the secret message into the image file
    embedMessage(image_file_ptr, embedded_message, num_pixels);

    // Free the memory allocated for the secret message
    free(embedded_message);
}

// Function to embed the secret message into the image file
void embedMessage(FILE* image_file_ptr, char* embedded_message, int num_pixels) {
    // Calculate the number of pixels for each byte
    int num_pixels_per_byte = num_pixels / 8;

    // Iterate over the embedded message
    for (int i = 0; i < num_pixels_per_byte; i++) {
        // Get the pixel value
        int pixel_value = readPixel(image_file_ptr);

        // Modify the pixel value
        pixel_value = (pixel_value & 0xFC) | (embedded_message[i] & 0x03) << 2;

        // Write the modified pixel value
        writePixel(image_file_ptr, pixel_value);
    }
}

// Function to read a pixel value from the image file
int readPixel(FILE* image_file_ptr) {
    unsigned char red, green, blue;
    fread(&red, 1, 1, image_file_ptr);
    fread(&green, 1, 1, image_file_ptr);
    fread(&blue, 1, 1, image_file_ptr);
    return (red << 16) | (green << 8) | blue;
}

// Function to write a pixel value to the image file
void writePixel(FILE* image_file_ptr, int pixel_value) {
    unsigned char red = (pixel_value & 0xFF0000) >> 16;
    unsigned char green = (pixel_value & 0x00FF00) >> 8;
    unsigned char blue = pixel_value & 0x0000FF;
    fwrite(&red, 1, 1, image_file_ptr);
    fwrite(&green, 1, 1, image_file_ptr);
    fwrite(&blue, 1, 1, image_file_ptr);
}