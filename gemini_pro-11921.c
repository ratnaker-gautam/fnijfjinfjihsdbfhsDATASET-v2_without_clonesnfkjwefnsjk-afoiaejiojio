//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Read an image from a file
unsigned char *read_image(char *filename, int *width, int *height) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, sizeof(unsigned char), 54, file) != 54) {
        perror("Error reading header");
        fclose(file);
        return NULL;
    }

    // Get the width and height of the image
    *width = header[18] + (header[19] << 8);
    *height = header[22] + (header[23] << 8);

    // Allocate memory for the image data
    unsigned char *data = malloc(*width * *height * 3);
    if (data == NULL) {
        perror("Error allocating memory for image data");
        fclose(file);
        return NULL;
    }

    // Read the image data
    if (fread(data, sizeof(unsigned char), *width * *height * 3, file) != *width * *height * 3) {
        perror("Error reading image data");
        fclose(file);
        free(data);
        return NULL;
    }

    fclose(file);
    return data;
}

// Write an image to a file
void write_image(char *filename, unsigned char *data, int width, int height) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the header
    unsigned char header[54];
    memset(header, 0, sizeof(unsigned char) * 54);
    header[0] = 'B';
    header[1] = 'M';
    header[2] = sizeof(unsigned char) * 54 + width * height * 3;
    header[10] = 54;
    header[14] = 40;
    header[18] = width;
    header[19] = width >> 8;
    header[22] = height;
    header[23] = height >> 8;
    header[26] = 1;
    header[28] = 24;
    fwrite(header, sizeof(unsigned char), 54, file);

    // Write the image data
    fwrite(data, sizeof(unsigned char), width * height * 3, file);

    fclose(file);
}

// Hide a message in an image
void hide_message(unsigned char *data, int width, int height, char *message) {
    int message_length = strlen(message);
    int message_index = 0;

    for (int i = 0; i < width * height * 3 && message_index < message_length; i++) {
        // Get the current pixel
        unsigned char pixel = data[i];

        // Get the least significant bit of the pixel
        unsigned char lsb = pixel & 1;

        // Replace the least significant bit with the next bit of the message
        data[i] = (pixel & ~1) | (message[message_index] & 1);

        // Increment the message index
        message_index++;
    }
}

// Extract a message from an image
char *extract_message(unsigned char *data, int width, int height) {
    int message_length = 0;
    int message_index = 0;

    // Read the first byte of the message
    unsigned char byte = 0;
    for (int i = 0; i < 8 && message_index < message_length; i++) {
        // Get the least significant bit of the pixel
        unsigned char lsb = data[i] & 1;

        // Shift the byte to the left by 1 bit
        byte <<= 1;

        // Add the least significant bit to the byte
        byte |= lsb;

        // Increment the message index
        message_index++;
    }

    // Get the length of the message
    message_length = byte;

    // Allocate memory for the message
    char *message = malloc(message_length + 1);
    if (message == NULL) {
        perror("Error allocating memory for message");
        return NULL;
    }

    // Read the rest of the message
    for (int i = 8; i < width * height * 3 && message_index < message_length; i++) {
        // Get the least significant bit of the pixel
        unsigned char lsb = data[i] & 1;

        // Shift the byte to the left by 1 bit
        byte <<= 1;

        // Add the least significant bit to the byte
        byte |= lsb;

        // Increment the message index
        message_index++;

        // If the message index is equal to the message length, then add a null terminator to the message
        if (message_index == message_length) {
            message[message_index] = '\0';
        }
    }

    return message;
}

// Print the usage information
void usage() {
    printf("Usage: steganography [options] <input_image> <output_image> <message>\n");
    printf("Options:\n");
    printf("  -e  Hide a message in an image\n");
    printf("  -d  Extract a message from an image\n");
    printf("Example:\n");
    printf("  steganography -e input.bmp output.bmp \"Hello world!\"\n");
    printf("  steganography -d output.bmp message.txt\n");
}

// Main function
int main(int argc, char **argv) {
    // Check the number of arguments
    if (argc < 5) {
        usage();
        return 1;
    }

    // Get the options
    char *option = argv[1];

    // Get the input image filename
    char *input_image = argv[2];

    // Get the output image filename
    char *output_image = argv[3];

    // Get the message
    char *message = argv[4];

    // Read the input image
    int width, height;
    unsigned char *data = read_image(input_image, &width, &height);
    if (data == NULL) {
        return 1;
    }

    // Hide the message in the image
    if (strcmp(option, "-e") == 0) {
        hide_message(data, width, height, message);
    } // Extract the message from the image
    else if (strcmp(option, "-d") == 0) {
        message = extract_message(data, width, height);
        if (message == NULL) {
            return 1;
        }
        printf("%s\n", message);
        free(message);
    } // Print the usage information for invalid options
    else {
        usage();
        return 1;
    }

    // Write the output image
    write_image(output_image, data, width, height);

    // Free the memory allocated for the image data
    free(data);

    return 0;
}