//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24

// Function to convert a character to ASCII art
char ascii_art(char c) {
    if (isalpha(c)) {
        return (c - 'A' + 1) % 26 + 'A';
    } else if (isdigit(c)) {
        return (c - '0' + 1) % 10 + '0';
    } else {
        return c;
    }
}

// Function to print ASCII art
void print_ascii_art(char* text, int width, int height) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%c", ascii_art(text[i * width + j]));
        }
        printf("\n");
    }
}

// Function to generate ASCII art from text
void generate_ascii_art(char* text) {
    int i, j;
    int width = strlen(text);
    int height = 1;

    // Determine the optimal height for the ASCII art
    while (height * width > MAX_WIDTH) {
        height--;
    }

    // Generate the ASCII art
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%c", ascii_art(text[i * width + j]));
        }
        printf("\n");
    }
}

int main() {
    char* text = "ASCII art generator example program";
    generate_ascii_art(text);
    return 0;
}