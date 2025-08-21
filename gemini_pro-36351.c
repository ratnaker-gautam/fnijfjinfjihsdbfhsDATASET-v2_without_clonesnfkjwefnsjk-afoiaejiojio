//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

char *text;
int width, height;

void print_art() {
    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            printf("%c", text[y * width + x]);
        }
        printf("\n");
    }
}

void generate_art() {
    int i, j;
    int char_width, char_height;
    char *font_data;

    // Get the font data
    font_data = (char *)malloc(MAX_WIDTH * MAX_HEIGHT);
    if (font_data == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for font data.\n");
        exit(EXIT_FAILURE);
    }
    for (i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        font_data[i] = ' ';
    }

    // Get the text to convert
    text = (char *)malloc(strlen(text) + 1);
    if (text == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for text.\n");
        exit(EXIT_FAILURE);
    }
    strcpy(text, text);

    // Get the character width and height
    char_width = strlen(text);
    char_height = 1;

    // Generate the ASCII art
    for (i = 0; i < char_width; i++) {
        for (j = 0; j < char_height; j++) {
            font_data[j * width + i] = text[i];
        }
    }

    // Print the ASCII art
    print_art();

    // Free the allocated memory
    free(font_data);
    free(text);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <text>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    text = argv[1];

    generate_art();

    return EXIT_SUCCESS;
}