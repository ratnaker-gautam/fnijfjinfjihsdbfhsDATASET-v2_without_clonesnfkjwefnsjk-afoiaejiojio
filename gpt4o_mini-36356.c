//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: high level of detail
#include <stdio.h>
#include <string.h>

#define ASCII_HEIGHT 5
#define ASCII_WIDTH 3

// Function prototypes
void initialize_ascii_map(char ascii_map[128][ASCII_HEIGHT][ASCII_WIDTH]);
void print_ascii(const char *input, char ascii_map[128][ASCII_HEIGHT][ASCII_WIDTH]);

// Function to initialize the ASCII character map
void initialize_ascii_map(char ascii_map[128][ASCII_HEIGHT][ASCII_WIDTH]) {
    // Initialize empty space for all characters
    for (int i = 0; i < 128; i++) {
        for (int j = 0; j < ASCII_HEIGHT; j++) {
            for (int k = 0; k < ASCII_WIDTH; k++) {
                ascii_map[i][j][k] = ' ';
            }
        }
    }

    // Define a simple ASCII representation of characters A to Z
    strcpy(ascii_map['A'][0], "  A  ");
    strcpy(ascii_map['A'][1], " A A ");
    strcpy(ascii_map['A'][2], "AAAAA");
    strcpy(ascii_map['A'][3], "A   A");
    strcpy(ascii_map['A'][4], "A   A");

    strcpy(ascii_map['B'][0], "BBBB ");
    strcpy(ascii_map['B'][1], "B   B");
    strcpy(ascii_map['B'][2], "BBBB ");
    strcpy(ascii_map['B'][3], "B   B");
    strcpy(ascii_map['B'][4], "BBBB ");

    // More characters can be added similarly…
    // For demo, we will add C and D as well
    strcpy(ascii_map['C'][0], " CCCC");
    strcpy(ascii_map['C'][1], "C    ");
    strcpy(ascii_map['C'][2], "C    ");
    strcpy(ascii_map['C'][3], "C    ");
    strcpy(ascii_map['C'][4], " CCCC");

    strcpy(ascii_map['D'][0], "DDDD ");
    strcpy(ascii_map['D'][1], "D   D");
    strcpy(ascii_map['D'][2], "D   D");
    strcpy(ascii_map['D'][3], "D   D");
    strcpy(ascii_map['D'][4], "DDDD ");

    // Initialize space for unutilized characters as a blank space
}

// Function to print the ASCII art
void print_ascii(const char *input, char ascii_map[128][ASCII_HEIGHT][ASCII_WIDTH]) {
    // Loop through every character in the input string
    for (int row = 0; row < ASCII_HEIGHT; row++) {
        for (int i = 0; input[i] != '\0'; i++) {
            char ch = input[i];
            // Display the ASCII representation
            if (ch >= 0 && ch < 128) {
                printf("%s", ascii_map[ch][row]);
            } else {
                printf("     "); // Fallback for non-defined characters
            }
        }
        printf("\n"); // Move to the next line after finishing a row
    }
}

int main() {
    char ascii_map[128][ASCII_HEIGHT][ASCII_WIDTH];
    char input[256];

    // Initialize the ASCII character map
    initialize_ascii_map(ascii_map);

    // Get user input
    printf("Enter a string (A-Z only, max 255 chars): ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character at the end of string
    input[strcspn(input, "\n")] = '\0';

    // Convert to uppercase if necessary
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] >= 'a' && input[i] <= 'z') {
            input[i] -= 32; // Convert lowercase to uppercase
        }
    }

    // Print the ASCII representation of the input string
    print_ascii(input, ascii_map);

    return 0;
}