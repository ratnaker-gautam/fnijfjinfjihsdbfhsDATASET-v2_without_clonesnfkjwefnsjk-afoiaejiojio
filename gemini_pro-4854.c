//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Pixel art character set
char charset[] = {
    ' ', '.', ',', '-', '=', '+', '*', '#', '%', '@',
    '&', '!', ':', ';', '?', '(', ')', '{', '}', '[',
    ']', '\\', '/', '_', '"', '\'', '^', '`', '|', '~'
};

// Pixel art color set
char colors[] = {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
    'A', 'B', 'C', 'D', 'E', 'F'
};

// Pixel art canvas
char canvas[100][100];

// Function to generate a random pixel art character
char random_char() {
    return charset[rand() % (sizeof(charset) / sizeof(char))];
}

// Function to generate a random pixel art color
char random_color() {
    return colors[rand() % (sizeof(colors) / sizeof(char))];
}

// Function to generate a pixel art image
void generate_image() {
    // Clear the canvas
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            canvas[i][j] = ' ';
        }
    }

    // Generate the image data
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            canvas[i][j] = random_char();
            canvas[i][j] = random_color();
        }
    }
}

// Function to print the pixel art image to the console
void print_image() {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Set random seed
    srand(time(NULL));

    // Generate the pixel art image
    generate_image();

    // Print the pixel art image to the console
    print_image();

    return 0;
}