//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define MAX_MESSAGE_SIZE 1024

typedef unsigned char byte;

// Read the image data from a file
byte* read_image(char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    // Read the image header
    byte header[54];
    if (fread(header, 1, 54, file) != 54) {
        fprintf(stderr, "Error reading image header from file: %s\n", filename);
        fclose(file);
        exit(EXIT_FAILURE);
    }

    // Get the image dimensions
    int width = *(int*)&header[18];
    int height = *(int*)&header[22];

    // Allocate memory for the image data
    byte* data = malloc(width * height * 3);
    if (!data) {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    // Read the image data
    if (fread(data, 1, width * height * 3, file) != width * height * 3) {
        fprintf(stderr, "Error reading image data from file: %s\n", filename);
        fclose(file);
        free(data);
        exit(EXIT_FAILURE);
    }

    fclose(file);

    return data;
}

// Write the image data to a file
void write_image(char* filename, byte* data, int width, int height) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    // Write the image header
    byte header[54] = {
        0x42, 0x4D, 0x36, 0x88, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x36, 0x00, 0x00, 0x00, 0x28, 0x00,
        0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x01, 0x00, 0x18, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0xC4, 0x0E, 0x00, 0x00, 0xC4, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    *(int*)&header[18] = width;
    *(int*)&header[22] = height;

    if (fwrite(header, 1, 54, file) != 54) {
        fprintf(stderr, "Error writing image header to file: %s\n", filename);
        fclose(file);
        free(data);
        exit(EXIT_FAILURE);
    }

    // Write the image data
    if (fwrite(data, 1, width * height * 3, file) != width * height * 3) {
        fprintf(stderr, "Error writing image data to file: %s\n", filename);
        fclose(file);
        free(data);
        exit(EXIT_FAILURE);
    }

    fclose(file);
}

// Embed the message in the image
void embed_message(byte* data, int width, int height, char* message) {
    int message_length = strlen(message);
    if (message_length > MAX_MESSAGE_SIZE) {
        fprintf(stderr, "Error: Message too long (maximum size: %d bytes)\n", MAX_MESSAGE_SIZE);
        exit(EXIT_FAILURE);
    }

    // Convert the message to binary
    byte* message_binary = malloc(message_length * 8);
    if (!message_binary) {
        fprintf(stderr, "Error allocating memory for message binary\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < message_length; i++) {
        for (int j = 0; j < 8; j++) {
            message_binary[i * 8 + j] = (message[i] >> j) & 1;
        }
    }

    // Embed the message in the image
    int index = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            for (int b = 0; b < 3; b++) {
                // Modify the least significant bit of the pixel
                data[y * width * 3 + x * 3 + b] = (data[y * width * 3 + x * 3 + b] & 0xFE) | message_binary[index++];

                // Stop if we have reached the end of the message
                if (index == message_length * 8) {
                    return;
                }
            }
        }
    }

    free(message_binary);
}

// Extract the message from the image
char* extract_message(byte* data, int width, int height) {
    // Allocate memory for the message
    char* message = malloc(MAX_MESSAGE_SIZE + 1);
    if (!message) {
        fprintf(stderr, "Error allocating memory for message\n");
        exit(EXIT_FAILURE);
    }

    // Extract the message from the image
    int index = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            for (int b = 0; b < 3; b++) {
                // Extract the least significant bit of the pixel
                message[index / 8] |= (data[y * width * 3 + x * 3 + b] & 1) << (index % 8);
                index++;

                // Stop if we have reached the end of the message
                if (index == MAX_MESSAGE_SIZE * 8) {
                    message[index / 8] = '\0';
                    return message;
                }
            }
        }
    }

    free(message);
    return NULL;
}

int main(int argc, char** argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input_image> <output_image> <message>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Read the input image
    byte* data = read_image(argv[1]);

    // Embed the message in the image
    embed_message(data, IMAGE_WIDTH, IMAGE_HEIGHT, argv[3]);

    // Write the output image
    write_image(argv[2], data, IMAGE_WIDTH, IMAGE_HEIGHT);

    // Extract the message from the image
    char* message = extract_message(data, IMAGE_WIDTH, IMAGE_HEIGHT);
    if (!message) {
        fprintf(stderr, "Error: Could not extract message from image\n");
        exit(EXIT_FAILURE);
    }

    // Print the message
    printf("Extracted message: %s\n", message);

    free(message);
    free(data);

    return 0;
}