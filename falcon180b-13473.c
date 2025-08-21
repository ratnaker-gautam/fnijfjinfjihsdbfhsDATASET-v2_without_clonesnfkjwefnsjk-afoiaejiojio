//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print the ASCII art
void print_ascii_art(char *text, int width, int height) {
    int i, j;

    // Calculate the number of spaces before and after the text
    int spaces_before = (width - strlen(text)) / 2;
    int spaces_after = width - strlen(text) - spaces_before;

    // Print the spaces before the text
    for (i = 0; i < spaces_before; i++) {
        printf(" ");
    }

    // Print the text
    printf("%s", text);

    // Print the spaces after the text
    for (i = 0; i < spaces_after; i++) {
        printf(" ");
    }

    // Print new line character
    printf("\n");
}

// Function to generate the ASCII art
void generate_ascii_art(char *text, int width, int height, int depth) {
    // Base case: depth is 0, print the ASCII art
    if (depth == 0) {
        print_ascii_art(text, width, height);
        return;
    }

    // Recursive case: divide the height by 2 and call the function recursively
    int new_height = height / 2;
    generate_ascii_art(text, width, new_height, depth - 1);

    // Print a new line character
    printf("\n");

    // Call the function recursively with the remaining height
    generate_ascii_art(text, width, new_height, depth - 1);
}

int main() {
    char *text = "Hello, World!";
    int width = 80;
    int height = 20;

    // Generate the ASCII art
    generate_ascii_art(text, width, height, 5);

    return 0;
}