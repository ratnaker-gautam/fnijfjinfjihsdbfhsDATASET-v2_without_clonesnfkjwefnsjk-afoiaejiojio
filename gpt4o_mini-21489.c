//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_MESSAGE_SIZE 128
#define MAX_IMAGE_SIZE 1024
#define LSB_MASK 0xFE

void embed_message(uint8_t *image, const char *message, int image_size) {
    int message_length = strlen(message);
    if (image_size < message_length + 1) {
        fprintf(stderr, "Image size too small to embed message.\n");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < message_length; i++) {
        image[i] = (image[i] & LSB_MASK) | (message[i] & 0x01);
    }
    // Embed the null-terminator of the string
    image[message_length] = (image[message_length] & LSB_MASK) | 0x00;
}

void extract_message(uint8_t *image, char *message, int max_size) {
    int i;
    for (i = 0; i < max_size; i++) {
        message[i] = (image[i] & 0x01);
        if (message[i] == 0) break; // Stop at null-terminator
    }
    message[i] = '\0'; // Null-terminate the extracted message
}

void display_image(uint8_t *image, int size) {
    printf("Image Data:\n");
    for (int i = 0; i < size; i++) {
        printf("%02X ", image[i]);
    }
    printf("\n");
}

int main() {
    uint8_t image[MAX_IMAGE_SIZE] = {
        0xFF, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0x00, 0x10,
        0x12, 0x14, 0x16, 0x18, 0x1A, 0x1C, 0x1E, 0x20
    };
    
    char message[MAX_MESSAGE_SIZE];
    char extracted_message[MAX_MESSAGE_SIZE];

    // Sample message to embed
    const char *message_to_embed = "Hi_There!";
    
    printf("Original Image:\n");
    display_image(image, sizeof(image));

    // Embed message
    embed_message(image, message_to_embed, sizeof(image));
    
    printf("\nImage after embedding:\n");
    display_image(image, sizeof(image));
    
    // Extract message
    extract_message(image, extracted_message, sizeof(extracted_message));
    
    printf("\nExtracted Message: %s\n", extracted_message);

    return 0;
}