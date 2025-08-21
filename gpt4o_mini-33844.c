//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256
#define ASCII_ART_WIDTH 80
#define ASCII_ART_HEIGHT 20

// Function to convert a single character to ASCII art
void char_to_ascii(char ch, char ascii_art[ASCII_ART_HEIGHT][ASCII_ART_WIDTH]) {
    const char *ascii_map[128][5] = {
        {' ', ' ', ' ', ' ', ' '}, // ASCII 0
        {' ', ' ', ' ', ' ', ' '}, // ASCII 1
        // ... (truncated for brevity)
        {'A', '## ', '# # ', '### ', '# # ', '# # '}, // A
        {'B', '## ', '# # ', '## ', '# # ', '## '}, // B
        {'C', ' # ', '# # ', '#   ', '# # ', ' # '}, // C
        // (this should continue for all other characters...)
        {'Z', '###', '  #', ' # ', '#  ', '###'}, // Z
        // Fill out map for punctuation, lower case, etc. 
        {' ', ' ', ' ', ' ', ' '}, // space
    };

    for (int row = 0; row < 5; row++) {
        if (ch < 0 || ch >= 128) {
            continue; // Invalid character check
        }
        // Copy ASCII art representation
        for (int col = 0; col < 4; col++) {
            ascii_art[row][col] = ascii_map[(int) ch][row][col];
        }
        ascii_art[row][4] = '\0'; // Null terminate
    }
}

// Function to print the ASCII art representation of a string
void print_ascii_art(const char *input) {
    char ascii_art[ASCII_ART_HEIGHT][ASCII_ART_WIDTH];

    // Initialize the output with spaces
    for (int i = 0; i < ASCII_ART_HEIGHT; i++) {
        for (int j = 0; j < ASCII_ART_WIDTH; j++) {
            ascii_art[i][j] = ' ';
        }
        ascii_art[i][ASCII_ART_WIDTH - 1] = '\0'; // Null terminate for each line
    }

    // Convert each character to ASCII art and combine results
    for (int col = 0; input[col] != '\0'; col++) {
        char_to_ascii(input[col], ascii_art);
        for (int row = 0; row < 5; row++) {
            strncat(ascii_art[row], " ", ASCII_ART_WIDTH - strlen(ascii_art[row]) - 1); // Separate characters
        }
    }

    // Print out the combined ASCII art
    for (int row = 0; row < 5; row++) {
        printf("%s\n", ascii_art[row]);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter a string to convert to ASCII art: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Remove the newline character

    print_ascii_art(input);

    return 0;
}