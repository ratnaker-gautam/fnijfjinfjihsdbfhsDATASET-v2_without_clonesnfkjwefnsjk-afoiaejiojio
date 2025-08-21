//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 1024
#define ASCII_WIDTH 5 // Each ASCII character will be displayed in a width of 5
#define MAX_ROWS 10   // Limit the number of rows of ASCII Art for each character
#define MAX_OUTPUT_LENGTH (ASCII_WIDTH * MAX_ROWS + 1)

void initializeAsciiArt(char asciiArt[128][MAX_ROWS][ASCII_WIDTH]) {
    // Simple ASCII art representation of some characters
    // Note: Only defining a few characters for demonstration purposes
    // Every character will have a representation in width of ASCII_WIDTH
    const char *art[128] = {
        "     ", // Space
        "  *  ", // A
        "**** ", // B
        " **  ", // C
        "**** ", // D
        "*****", // E
        // Add more characters as needed
    };

    for (int i = 0; i < 128; i++) {
        for (int j = 0; j < MAX_ROWS; j++) {
            strcpy(asciiArt[i][j], "     "); // Default to a blank
        }
        if (art[i]) {
            strncpy(asciiArt[i][0], art[i], ASCII_WIDTH);
            // Repeat for the additional lines if needed (for more complex characters)
            for (int j = 1; j < MAX_ROWS; ++j) {
                strcpy(asciiArt[i][j], art[i] ? art[i] : "     "); // Assign same art for this simple example
            }
        }
    }
}

void convertTextToAsciiArt(const char *input, char asciiArt[128][MAX_ROWS][ASCII_WIDTH]) {
    for (int i = 0; i < strlen(input); i++) {
        unsigned char c = (unsigned char)input[i];
        if (c < 128) { // Basic ASCII check
            for (int row = 0; row < MAX_ROWS; row++) {
                printf("%s ", asciiArt[c][row]); // Print in line for ASCII Art
            }
            printf("\n");
        }
    }
}

int main() {
    char asciiArt[128][MAX_ROWS][ASCII_WIDTH];
    initializeAsciiArt(asciiArt);

    char input[MAX_INPUT_LENGTH];
    
    printf("Enter text to convert to ASCII art (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        // Convert text to ASCII Art
        convertTextToAsciiArt(input, asciiArt);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}