//Code Llama-13B DATASET v1.0 Category: Pixel Art Generator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the pixel art image
#define WIDTH 32
#define HEIGHT 32

// Define the number of colors to use
#define NUM_COLORS 8

// Define the color palette
int palette[NUM_COLORS][3] = {
    {255, 0, 0},   // Red
    {0, 255, 0},   // Green
    {0, 0, 255},   // Blue
    {255, 255, 0}, // Yellow
    {255, 0, 255}, // Magenta
    {0, 255, 255}, // Cyan
    {128, 128, 128}, // Grey
    {0, 0, 0}    // Black
};

// Define the image data
int image[WIDTH][HEIGHT][3];

// Function to generate a random pixel art image
void generate_image() {
    // Set the random seed
    srand(time(NULL));

    // Loop over each pixel in the image
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            // Generate a random color index
            int color_index = rand() % NUM_COLORS;

            // Set the color of the pixel
            image[x][y][0] = palette[color_index][0];
            image[x][y][1] = palette[color_index][1];
            image[x][y][2] = palette[color_index][2];
        }
    }
}

// Function to save the image to a file
void save_image(const char* filename) {
    // Open the file for writing
    FILE* file = fopen(filename, "w");

    // Check if the file was opened successfully
    if (file == NULL) {
        printf("Error: Could not open file %s for writing\n", filename);
        return;
    }

    // Loop over each pixel in the image
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            // Write the color values to the file
            fprintf(file, "%d,%d,%d", image[x][y][0], image[x][y][1], image[x][y][2]);

            // Check if we're at the end of a row
            if (y == HEIGHT - 1) {
                // Write a newline character to the file
                fprintf(file, "\n");
            } else {
                // Write a comma character to the file
                fprintf(file, ",");
            }
        }
    }

    // Close the file
    fclose(file);
}

// Function to display the image in the console
void display_image() {
    // Loop over each pixel in the image
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            // Print the color values to the console
            printf("%d,%d,%d", image[x][y][0], image[x][y][1], image[x][y][2]);

            // Check if we're at the end of a row
            if (y == HEIGHT - 1) {
                // Print a newline character to the console
                printf("\n");
            } else {
                // Print a comma character to the console
                printf(",");
            }
        }
    }
}

int main() {
    // Generate a random pixel art image
    generate_image();

    // Save the image to a file
    save_image("image.txt");

    // Display the image in the console
    display_image();

    return 0;
}