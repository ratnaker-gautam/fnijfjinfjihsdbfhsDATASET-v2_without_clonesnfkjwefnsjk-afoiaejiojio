//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} RGBPixel;

typedef struct {
    int width;
    int height;
    RGBPixel *pixels;
} Image;

Image *load_image(const char *filename) {
    // Open the image file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening image file: %s\n", filename);
        return NULL;
    }

    // Read the image header
    unsigned char header[54];
    if (fread(header, 54, 1, fp) != 1) {
        fprintf(stderr, "Error reading image header: %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check if the image is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: not a BMP file: %s\n", filename);
        fclose(fp);
        return NULL;
    }

    // Get the image width and height
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image pixels
    RGBPixel *pixels = malloc(width * height * sizeof(RGBPixel));
    if (pixels == NULL) {
        fprintf(stderr, "Error allocating memory for image pixels\n");
        fclose(fp);
        return NULL;
    }

    // Read the image pixels
    if (fread(pixels, width * height * sizeof(RGBPixel), 1, fp) != 1) {
        fprintf(stderr, "Error reading image pixels: %s\n", filename);
        free(pixels);
        fclose(fp);
        return NULL;
    }

    // Close the image file
    fclose(fp);

    // Create and return the image struct
    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        fprintf(stderr, "Error allocating memory for image struct\n");
        free(pixels);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->pixels = pixels;

    return image;
}

void save_image(const Image *image, const char *filename) {
    // Open the image file
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening image file: %s\n", filename);
        return;
    }

    // Write the image header
    unsigned char header[54];
    header[0] = 'B';
    header[1] = 'M';
    *(int *)&header[2] = 54 + image->width * image->height * 3;
    *(int *)&header[10] = 54;
    *(int *)&header[14] = 40;
    *(int *)&header[18] = image->width;
    *(int *)&header[22] = image->height;
    *(short *)&header[26] = 1;
    *(short *)&header[28] = 24;
    *(int *)&header[30] = 0;
    *(int *)&header[34] = 0;
    *(int *)&header[38] = 0;
    *(int *)&header[42] = 0;
    *(int *)&header[46] = 0;
    *(int *)&header[50] = 0;
    fwrite(header, 54, 1, fp);

    // Write the image pixels
    fwrite(image->pixels, image->width * image->height * sizeof(RGBPixel), 1, fp);

    // Close the image file
    fclose(fp);
}

void hide_message(Image *image, const char *message) {
    int message_length = strlen(message);

    // Store the message length in the first pixel
    image->pixels[0].red = message_length;

    // Store the message in the remaining pixels
    int i;
    for (i = 0; i < message_length; i++) {
        image->pixels[i + 1].red = (unsigned char)message[i];
    }
}

char *extract_message(const Image *image) {
    int message_length = image->pixels[0].red;

    // Allocate memory for the message
    char *message = malloc(message_length + 1);
    if (message == NULL) {
        fprintf(stderr, "Error allocating memory for message\n");
        return NULL;
    }

    // Extract the message from the pixels
    int i;
    for (i = 0; i < message_length; i++) {
        message[i] = (char)image->pixels[i + 1].red;
    }

    // Add a null terminator to the message
    message[message_length] = '\0';

    return message;
}

int main() {
    // Load the image
    Image *image = load_image("image.bmp");
    if (image == NULL) {
        fprintf(stderr, "Error loading image\n");
        return 1;
    }

    // Hide a message in the image
    hide_message(image, "Hello, world!");

    // Save the modified image
    save_image(image, "image_with_message.bmp");

    // Free the image
    free(image->pixels);
    free(image);

    // Load the modified image and extract the message
    Image *image_with_message = load_image("image_with_message.bmp");
    if (image_with_message == NULL) {
        fprintf(stderr, "Error loading modified image\n");
        return 1;
    }

    char *message = extract_message(image_with_message);
    if (message == NULL) {
        fprintf(stderr, "Error extracting message\n");
        free(image_with_message->pixels);
        free(image_with_message);
        return 1;
    }

    // Print the message
    printf("%s\n", message);

    // Free the message and the modified image
    free(message);
    free(image_with_message->pixels);
    free(image_with_message);

    return 0;
}