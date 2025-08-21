//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define CHARS " ,;.:-=+*#%@"

int main() {

    // Get the image filename from the user.
    char filename[256];
    printf("Enter the image filename: ");
    scanf("%s", filename);

    // Open the image file.
    FILE *image = fopen(filename, "rb");
    if (image == NULL) {
        printf("Error opening image file.\n");
        return 1;
    }

    // Get the image dimensions.
    int width, height;
    fread(&width, sizeof(int), 1, image);
    fread(&height, sizeof(int), 1, image);

    // Create an array to store the image data.
    unsigned char *data = malloc(width * height * 3);
    if (data == NULL) {
        printf("Error allocating memory for image data.\n");
        return 1;
    }

    // Read the image data from the file.
    fread(data, sizeof(unsigned char), width * height * 3, image);

    // Close the image file.
    fclose(image);

    // Convert the image data to ASCII art.
    char *ascii = malloc(width * height);
    if (ascii == NULL) {
        printf("Error allocating memory for ASCII art.\n");
        return 1;
    }

    for (int i = 0; i < width * height; i++) {
        // Get the average of the red, green, and blue values.
        unsigned char average = (data[3 * i] + data[3 * i + 1] + data[3 * i + 2]) / 3;

        // Convert the average value to an ASCII character.
        ascii[i] = CHARS[average / 16];
    }

    // Print the ASCII art to the console.
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", ascii[i * width + j]);
        }
        printf("\n");
    }

    // Free the memory allocated for the image data and ASCII art.
    free(data);
    free(ascii);

    return 0;
}