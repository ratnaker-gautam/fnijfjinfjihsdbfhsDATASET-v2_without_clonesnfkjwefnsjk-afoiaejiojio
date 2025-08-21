//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define MAX_PIXELS (MAX_WIDTH * MAX_HEIGHT)

// Define the pixel array
typedef struct {
    int x;
    int y;
    char value;
} Pixel;

Pixel pixels[MAX_PIXELS];

// Function to read the image file
void readImage(const char* filename, int* width, int* height) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fseek(file, 18, SEEK_SET); // Skip header
    fread(pixels, sizeof(Pixel), MAX_PIXELS, file);

    fclose(file);

    *width = MAX_WIDTH;
    *height = MAX_HEIGHT;
}

// Function to convert the pixel array to ASCII art
void convertToASCII(int width, int height) {
    printf("P6\n%d %d\n255\n", width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Pixel pixel = pixels[y * width + x];
            printf("%c", pixel.value);
        }
        printf("\n");
    }
}

// Main function
int main(int argc, char** argv) {
    if (argc < 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }

    int width, height;
    readImage(argv[1], &width, &height);
    convertToASCII(width, height);

    return 0;
}