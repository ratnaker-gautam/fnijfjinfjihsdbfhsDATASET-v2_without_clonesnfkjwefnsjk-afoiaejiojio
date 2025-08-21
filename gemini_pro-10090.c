//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the ASCII art data
typedef struct {
    char *art;
    int width;
    int height;
} ASCIIArt;

// Function to create a new ASCII art object
ASCIIArt *new_ascii_art(char *art, int width, int height) {
    ASCIIArt *ascii_art = malloc(sizeof(ASCIIArt));
    ascii_art->art = art;
    ascii_art->width = width;
    ascii_art->height = height;
    return ascii_art;
}

// Function to free the memory allocated for an ASCII art object
void free_ascii_art(ASCIIArt *ascii_art) {
    free(ascii_art->art);
    free(ascii_art);
}

// Function to generate ASCII art from a text string
ASCIIArt *generate_ascii_art(char *text) {
    // Calculate the width and height of the ASCII art
    int width = strlen(text);
    int height = 1;

    // Create a string to store the ASCII art
    char *art = malloc(width * height * sizeof(char));

    // Copy the text into the ASCII art string
    strcpy(art, text);

    // Create a new ASCII art object
    ASCIIArt *ascii_art = new_ascii_art(art, width, height);

    // Return the ASCII art object
    return ascii_art;
}

// Function to print ASCII art to the console
void print_ascii_art(ASCIIArt *ascii_art) {
    // Print the ASCII art to the console
    for (int i = 0; i < ascii_art->height; i++) {
        for (int j = 0; j < ascii_art->width; j++) {
            printf("%c", ascii_art->art[i * ascii_art->width + j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Get the text to generate ASCII art from
    char *text = "Hello, world!";

    // Generate the ASCII art
    ASCIIArt *ascii_art = generate_ascii_art(text);

    // Print the ASCII art to the console
    print_ascii_art(ascii_art);

    // Free the memory allocated for the ASCII art
    free_ascii_art(ascii_art);

    return 0;
}