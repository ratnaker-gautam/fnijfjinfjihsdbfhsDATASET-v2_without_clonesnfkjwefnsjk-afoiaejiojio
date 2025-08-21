//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 500
#define MAX_HEIGHT 500
#define MAX_COLORS 256

// Define the color palette
int palette[MAX_COLORS];

// Define the image data
int width, height;
int **pixels;

// Define the output file name
char output_filename[256];

// Function to initialize the color palette
void init_palette() {
    int i;
    for(i=0; i<MAX_COLORS; i++) {
        palette[i] = i;
    }
}

// Function to generate a random color
int get_random_color() {
    int i;
    i = rand() % MAX_COLORS;
    return palette[i];
}

// Function to generate the image data
void generate_image() {
    int x, y;
    int color;

    // Initialize the image data
    width = rand() % MAX_WIDTH + 1;
    height = rand() % MAX_HEIGHT + 1;
    pixels = (int **)malloc(height * sizeof(int *));
    for(y=0; y<height; y++) {
        pixels[y] = (int *)malloc(width * sizeof(int));
    }

    // Generate the image data
    for(y=0; y<height; y++) {
        for(x=0; x<width; x++) {
            color = get_random_color();
            pixels[y][x] = color;
        }
    }
}

// Function to save the image to a file
void save_image(char *filename) {
    int x, y;
    FILE *fp;

    // Open the output file
    fp = fopen(filename, "wb");
    if(fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    // Write the header
    fprintf(fp, "P6\n%d %d\n%d\n", width, height, 255);

    // Write the image data
    for(y=0; y<height; y++) {
        for(x=0; x<width; x++) {
            fprintf(fp, "%d ", pixels[y][x]);
        }
    }

    // Close the output file
    fclose(fp);
}

// Function to free the memory used by the image data
void free_image() {
    int y;
    for(y=0; y<height; y++) {
        free(pixels[y]);
    }
    free(pixels);
}

// Function to generate a pixel art image
void generate_pixel_art() {
    int i;

    // Initialize the color palette
    init_palette();

    // Generate the image data
    generate_image();

    // Save the image to a file
    sprintf(output_filename, "pixel_art_%d.png", rand());
    save_image(output_filename);

    // Print the filename
    printf("Generated pixel art image: %s\n", output_filename);
}

// Main function
int main() {
    srand(time(NULL));
    generate_pixel_art();
    return 0;
}