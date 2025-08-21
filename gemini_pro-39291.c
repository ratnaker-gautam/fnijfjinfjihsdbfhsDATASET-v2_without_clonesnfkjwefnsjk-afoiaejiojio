//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold the image data
typedef struct {
    unsigned char *data;  // Pointer to the image data
    int width;            // Width of the image
    int height;           // Height of the image
    int channels;         // Number of channels (1 for grayscale, 3 for RGB)
} Image;

// Function to load an image from a file
Image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }

    // Read the header information
    unsigned char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        fprintf(stderr, "Error reading file header\n");
        fclose(fp);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: not a BMP file\n");
        fclose(fp);
        return NULL;
    }

    // Extract the image dimensions and number of channels
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];
    int channels = header[28] / 8;  // 1 for grayscale, 3 for RGB

    // Allocate memory for the image data
    Image *image = (Image *)malloc(sizeof(Image));
    image->data = (unsigned char *)malloc(width * height * channels);
    if (image->data == NULL) {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(fp);
        free(image);
        return NULL;
    }

    // Read the image data
    if (fread(image->data, 1, width * height * channels, fp) != width * height * channels) {
        fprintf(stderr, "Error reading image data\n");
        fclose(fp);
        free(image->data);
        free(image);
        return NULL;
    }

    // Close the file
    fclose(fp);

    // Set the image dimensions and number of channels
    image->width = width;
    image->height = height;
    image->channels = channels;

    return image;
}

// Function to save an image to a file
void save_image(const char *filename, Image *image) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    // Write the header information
    unsigned char header[54];
    memset(header, 0, sizeof(header));
    header[0] = 'B';
    header[1] = 'M';
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    header[28] = image->channels * 8;  // 1 for grayscale, 3 for RGB

    fwrite(header, 1, 54, fp);

    // Write the image data
    fwrite(image->data, 1, image->width * image->height * image->channels, fp);

    // Close the file
    fclose(fp);
}

// Function to hide a message in an image
void hide_message(Image *image, const char *message) {
    int message_length = strlen(message);
    int i, j, k;

    // Iterate over each pixel in the image
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            // Iterate over each channel in the pixel
            for (k = 0; k < image->channels; k++) {
                // If we have reached the end of the message, stop
                if (message_length <= 0) {
                    return;
                }

                // Get the least significant bit of the message
                int bit = message[message_length - 1] & 1;

                // Set the least significant bit of the pixel to the message bit
                image->data[i * image->width * image->channels + j * image->channels + k] =
                    (image->data[i * image->width * image->channels + j * image->channels + k] & ~1) | bit;

                // Remove the least significant bit from the message
                message_length--;
            }
        }
    }
}

// Function to extract a message from an image
char *extract_message(Image *image) {
    int message_length = 0;
    int i, j, k;
    char *message = (char *)malloc(message_length + 1);
    if (message == NULL) {
        fprintf(stderr, "Error allocating memory for message\n");
        return NULL;
    }

    // Iterate over each pixel in the image
    for (i = 0; i < image->height; i++) {
        for (j = 0; j < image->width; j++) {
            // Iterate over each channel in the pixel
            for (k = 0; k < image->channels; k++) {
                // Get the least significant bit of the pixel
                int bit = image->data[i * image->width * image->channels + j * image->channels + k] & 1;

                // Add the least significant bit to the message
                message[message_length] = (message[message_length] << 1) | bit;

                // Increment the message length
                message_length++;

                // If the message length is greater than 0 and the least significant bit is 0, we have reached the end of the message
                if (message_length > 0 && bit == 0) {
                    // Null-terminate the message
                    message[message_length] = '\0';

                    return message;
                }
            }
        }
    }

    return NULL;
}

int main() {
    // Load the image
    Image *image = load_image("input.bmp");
    if (image == NULL) {
        return 1;
    }

    // Hide the message in the image
    char *message = "Hello, world!";
    hide_message(image, message);

    // Save the stego image
    save_image("output.bmp", image);

    // Free the image
    free(image->data);
    free(image);

    // Load the stego image
    Image *stego_image = load_image("output.bmp");
    if (stego_image == NULL) {
        return 1;
    }

    // Extract the message from the image
    char *extracted_message = extract_message(stego_image);
    if (extracted_message == NULL) {
        fprintf(stderr, "Error extracting message from image\n");
        free(stego_image->data);
        free(stego_image);
        return 1;
    }

    // Print the extracted message
    printf("Extracted message: %s\n", extracted_message);

    // Free the extracted message
    free(extracted_message);

    // Free the stego image
    free(stego_image->data);
    free(stego_image);

    return 0;
}