//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

// Function to print the ASCII art
void print_ascii_art(char *art, int width, int height) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%c", art[i * width + j]);
        }
        printf("\n");
    }
}

// Function to generate the ASCII art from the input text
void generate_ascii_art(char *text, char *art, int width, int height) {
    int i, j, k, l;
    int x = (width - strlen(text)) / 2;
    int y = (height - 1) / 2;

    for (i = 0; i < strlen(text); i++) {
        art[i * height + y] = text[i];
    }

    // Fill the remaining space with random ASCII characters
    for (i = strlen(text); i < height; i++) {
        for (j = 0; j < width; j++) {
            art[i * width + j] = rand() % 128;
        }
    }
}

int main() {
    char input_text[MAX_WIDTH];
    char ascii_art[MAX_WIDTH * MAX_HEIGHT];

    // Get the input text from the user
    printf("Enter the input text: ");
    fgets(input_text, MAX_WIDTH, stdin);
    input_text[strcspn(input_text, "\n")] = '\0';

    // Generate the ASCII art
    generate_ascii_art(input_text, ascii_art, MAX_WIDTH, MAX_HEIGHT);

    // Print the ASCII art
    printf("\n");
    print_ascii_art(ascii_art, MAX_WIDTH, MAX_HEIGHT);

    return 0;
}