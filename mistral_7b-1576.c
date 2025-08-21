//MISTRAL-7B DATASET v1.0 Category: Image Steganography ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>

// Function to embed secret message in an image
void hide_message(unsigned char image[3][512][3], char *message, int len, int x, int y) {
    int i, j, r, g, b, index;
    double luma;

    for (i = 0; i < len; i++) {
        index = message[i];
        if (index < 0 || index > 255) {
            printf("Error: Invalid character '%c' in message.\n", message[i]);
            exit(1);
        }

        r = image[x][y][0];
        g = image[x][y][1];
        b = image[x][y][2];

        luma = 0.299 * r + 0.587 * g + 0.114 * b; // Calculate luma value

        // Embed character in R component
        r += (int)pow(index, 2.0) / (10.0 * pow(2.0, 10.0)) * (255.0 / 3.0);

        // Limit R value to the valid range
        if (r < 0) r = 0;
        if (r > 255) r = 255;

        image[x][y][0] = (unsigned char)r;

        y++;
        if (y >= 512) {
            x++;
            if (x >= 3 || y < 512) { // To avoid going out of the image boundaries
                y = 0;
            }
        }
    }
}

// Function to extract secret message from an image
char *extract_message(unsigned char image[3][512][3], int x, int y, int *len) {
    char *message = malloc(512 * 3 * 3 * sizeof(char));
    int i, j, r, index, luma;

    for (i = 0; i < 512 * 3 * 3; i++) {
        r = image[x][y][0];
        luma = r * (3.0 / 2.0); // Calculate luma value from R component

        // Find the index of the character
        for (index = 0; index < 256; index++) {
            if (luma <= (double)(pow(index, 2.0) / (10.0 * pow(2.0, 10.0)))) {
                message[i] = (char)index;
                break;
            }
        }

        x++;
        if (x >= 3 || y < 512) {
            x = 0;
            y++;
            if (y >= 512) {
                y = 0;
            }
        }
    }

    *len = i;
    return message;
}

int main() {
    unsigned char image[3][512][3];
    char message[100] = "The quick brown fox jumps over the lazy dog.";
    int len, x = 0, y = 0;
    char *extracted_message;

    // Initialize the image with random values
    srand(time(NULL));
    for (int i = 0; i < 3 * 512 * 512; i++) {
        image[i / 512][i % 512][0] = (unsigned char)(rand() % 256);
        image[i / 512][i % 512][1] = (unsigned char)(rand() % 256);
        image[i / 512][i % 512][2] = (unsigned char)(rand() % 256);
    }

    // Embed the message in the image
    hide_message(image, message, strlen(message), x, y);

    // Extract the message from the image
    extracted_message = extract_message(image, x, y, &len);

    // Compare the embedded and extracted messages
    if (strcmp(message, extracted_message) == 0) {
        printf("Message embedded and extracted successfully!\n");
    } else {
        printf("Error: Message not embedded or extracted correctly.\n");
    }

    free(extracted_message);
    return 0;
}