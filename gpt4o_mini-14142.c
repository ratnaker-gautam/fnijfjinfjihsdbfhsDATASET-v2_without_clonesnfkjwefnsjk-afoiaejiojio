//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25
#define ASCII_CHARS 95

// Define ASCII character map
const char *ascii_map[ASCII_CHARS] = {
    "   ", "   ", "  *", "  *", "  *", "  *", "  *", "   ", "   ", "   ",
    " * ", "   ", " * ", "  *", "  *", "  *", "   ", "   ", "   ", "   ",
    " * ", "  *", "  *", "  *", "   ", "   ", "   ", "   ", "   ", "   ",
    "* * ", "   ", " * ", "   ", "   ", "   ", " * ", "   ", " * ", "   ",
    "   ", "   ", " * ", " * ", " * ", "   ", "   ", "   ", "   ", "   ",
    "   ", " * ", "   ", "   ", "   ", "  *", " * ", "   ", "   ", "   ",
    "  *", "  *", "  *", "   ", "   ", " * ", "   ", "   ", "   ", "   ",
    "   ", "  *", "  *", "   ", "   ", "   ", "   ", "   ", " * ", " * ",
    "  *", " * ", "   ", " * ", " * ", "   ", "   ", "   ", "   ", "   ",
    "   ", "   ", "  *", "   ", "   ", " * ", "   ", "   ", "   ", "   ",
    "   ", "   ", "   ", " * ", " * ", " * ", "   ", "   ", "   ", "   ",
    "   ", "   ", "  *", " * ", "   ", "   ", "   ", "   ", "   ", "   ",
    "   ", "   ", " * ", " * ", "   ", "   ", "   ", "   ", "  *", " * ",
};

// Function to convert a character to ASCII art representation
void char_to_ascii(char c, char output[MAX_HEIGHT][MAX_WIDTH]) {
    if (c < ' ' || c > '~') {
        return;
    }

    int index = c - ' ';
    const char *ascii_character = ascii_map[index];

    int idx = 0;
    for (int i = 0; i < strlen(ascii_character); i++) {
        output[i / 3][(i % 3) * 2] = ascii_character[i];
        if ((i + 1) % 3 == 0) {
            output[i / 3][MAX_WIDTH - 1] = '\0'; // Null terminate row
        }
    }
}

// Function to initialize the output array
void initialize_output(char output[MAX_HEIGHT][MAX_WIDTH]) {
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH; j++) {
            output[i][j] = ' ';
        }
        output[i][MAX_WIDTH - 1] = '\0'; // Null terminate each row
    }
}

// Function to generate ASCII art for a given string
void generate_asciiArt(const char *input, char output[MAX_HEIGHT][MAX_WIDTH]) {
    initialize_output(output);
    for (int i = 0; i < strlen(input); i++) {
        char ascii_char[MAX_HEIGHT][MAX_WIDTH] = {0};
        char_to_ascii(input[i], ascii_char);

        for (int row = 0; row < MAX_HEIGHT; row++) {
            for (int col = 0; col < 3 * i; col++) {
                if (col < strlen(ascii_char[row])) {
                    output[row][col + (i * 2)] = ascii_char[row][col];
                }
            }
        }
    }
}

// Function to print the ASCII art
void print_asciiArt(char output[MAX_HEIGHT][MAX_WIDTH]) {
    for (int i = 0; i < MAX_HEIGHT; i++) {
        printf("%s\n", output[i]);
    }
}

int main() {
    char input[100];
    char output[MAX_HEIGHT][MAX_WIDTH];

    printf("Enter a string (max 99 characters): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    generate_asciiArt(input, output);
    print_asciiArt(output);

    return 0;
}