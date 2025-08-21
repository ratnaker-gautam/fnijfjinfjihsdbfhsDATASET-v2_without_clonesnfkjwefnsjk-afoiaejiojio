//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Hide a secret message inside an image.

int main() {
    char *filename = "image.bmp";
    char *secret = "This is a secret message.";

    // Open the image file.
    FILE *image = fopen(filename, "rb");
    if (image == NULL) {
        perror("Error opening image file");
        return 1;
    }

    // Get the size of the image file.
    fseek(image, 0, SEEK_END);
    long size = ftell(image);
    fseek(image, 0, SEEK_SET);

    // Read the image data into a buffer.
    unsigned char *data = malloc(size);
    if (data == NULL) {
        perror("Error allocating memory for image data");
        fclose(image);
        return 1;
    }
    fread(data, 1, size, image);

    // Hide the secret message in the image data.
    int i, j, k;
    for (i = 0, j = 0; i < size && j < strlen(secret); i++) {
        if (data[i] % 2 == 0) {
            data[i] |= 1;
        } else {
            data[i] &= ~1;
        }
        if (secret[j] & 1) {
            data[i] |= 1;
        } else {
            data[i] &= ~1;
        }
        j++;
    }

    // Write the modified image data back to the file.
    fseek(image, 0, SEEK_SET);
    fwrite(data, 1, size, image);

    // Close the image file.
    fclose(image);

    // Free the memory allocated for the image data.
    free(data);

    // Print a success message.
    printf("Secret message hidden in image file.\n");

    return 0;
}