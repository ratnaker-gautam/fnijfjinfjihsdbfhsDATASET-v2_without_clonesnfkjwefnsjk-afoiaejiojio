//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    char *text = "ASCII ART GENERATOR";
    int text_length = strlen(text);

    // Create a 2D array of characters to represent the ASCII art
    char art[HEIGHT][WIDTH];

    // Print the header
    printf("Cyberpunk ASCII Art Generator\n\n");

    // Initialize the array with spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art[i][j] = ' ';
        }
    }

    // Draw the text in the center of the array
    int start_column = (WIDTH - text_length) / 2;
    for (int i = 0; i < text_length; i++) {
        art[HEIGHT / 2][start_column + i] = text[i];
    }

    // Draw a border around the text
    for (int i = 0; i < HEIGHT; i++) {
        art[i][0] = '|';
        art[i][WIDTH - 1] = '|';
    }
    for (int i = 0; i < WIDTH; i++) {
        art[0][i] = '-';
        art[HEIGHT - 1][i] = '-';
    }

    // Add some cyberpunk effects
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (art[i][j] == ' ') {
                // Randomly generate a character
                int rand_num = rand() % 256;
                char rand_char = (char)rand_num;

                // If the character is a space, replace it with a random character
                if (rand_char == ' ') {
                    rand_char = '█';
                }

                // Add the random character to the array
                art[i][j] = rand_char;
            }
        }
    }

    // Print the ASCII art
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", art[i][j]);
        }
        printf("\n");
    }

    return 0;
}