//Code Llama-13B DATASET v1.0 Category: Image Steganography ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_MESSAGE_LEN 1000

typedef struct {
    int r;
    int g;
    int b;
} Pixel;

void encode_image(char* message, char* filename) {
    // Open the image file
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return;
    }

    // Read the image into memory
    Pixel image[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Pixel pixel;
            fread(&pixel.r, sizeof(int), 1, file);
            fread(&pixel.g, sizeof(int), 1, file);
            fread(&pixel.b, sizeof(int), 1, file);
            image[x][y] = pixel;
        }
    }

    // Encode the message into the image
    int message_len = strlen(message);
    for (int i = 0; i < message_len; i++) {
        int x = i % WIDTH;
        int y = i / WIDTH;
        Pixel pixel = image[x][y];
        pixel.r = pixel.r ^ (message[i] >> 4);
        pixel.g = pixel.g ^ (message[i] & 0xF);
        image[x][y] = pixel;
    }

    // Write the encoded image back to the file
    fclose(file);
    file = fopen(filename, "wb");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Pixel pixel = image[x][y];
            fwrite(&pixel.r, sizeof(int), 1, file);
            fwrite(&pixel.g, sizeof(int), 1, file);
            fwrite(&pixel.b, sizeof(int), 1, file);
        }
    }
    fclose(file);
}

void decode_image(char* filename) {
    // Open the image file
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return;
    }

    // Read the image into memory
    Pixel image[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Pixel pixel;
            fread(&pixel.r, sizeof(int), 1, file);
            fread(&pixel.g, sizeof(int), 1, file);
            fread(&pixel.b, sizeof(int), 1, file);
            image[x][y] = pixel;
        }
    }

    // Decode the message from the image
    char message[MAX_MESSAGE_LEN];
    int message_len = 0;
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int x = i % WIDTH;
        int y = i / WIDTH;
        Pixel pixel = image[x][y];
        message[i] = (pixel.r >> 4) ^ (pixel.g & 0xF);
        message_len++;
    }

    // Print the decoded message
    printf("Decoded message: %s\n", message);
}

int main() {
    char message[] = "This is a secret message.";
    char filename[] = "image.bmp";

    encode_image(message, filename);
    decode_image(filename);

    return 0;
}