//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A pixel is represented by a char, which can be any of the following:
// ' ', '.', ',', '-', '=', '+', '*', '#', '@', '%', '$', '!'
char pixels[] = " .,-=+*#@$!%";

// The size of the output image
int width = 80, height = 25;

// The input text
char *text = "Hello, ASCII art!";

// The output image
char *image;

// Allocate memory for the output image
void alloc_image() {
    image = malloc(width * height * sizeof(char));
    if (image == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for the output image.\n");
        exit(1);
    }
}

// Free the memory allocated for the output image
void free_image() {
    free(image);
}

// Clear the output image
void clear_image() {
    memset(image, ' ', width * height * sizeof(char));
}

// Draw a string on the output image
void draw_string(int x, int y, char *s) {
    int i, j;
    for (i = 0; i < strlen(s); i++) {
        for (j = 0; j < 8; j++) {
            image[(y + j) * width + (x + i) * 8 + j] = s[i] == ' ' ? ' ' : pixels[rand() % (sizeof(pixels) - 1)];
        }
    }
}

// Generate the ASCII art
void generate_art() {
    int i, j;
    // Clear the output image
    clear_image();

    // Draw the text on the output image
    draw_string(width / 2 - strlen(text) * 4, height / 2 - 4, text);

    // Add some random noise to the output image
    for (i = 0; i < width * height; i++) {
        if (rand() % 100 < 5) {
            image[i] = pixels[rand() % (sizeof(pixels) - 1)];
        }
    }
}

// Print the ASCII art to the console
void print_art() {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            putchar(image[i * width + j]);
        }
        putchar('\n');
    }
}

int main() {
    // Allocate memory for the output image
    alloc_image();

    // Generate the ASCII art
    generate_art();

    // Print the ASCII art to the console
    print_art();

    // Free the memory allocated for the output image
    free_image();

    return 0;
}