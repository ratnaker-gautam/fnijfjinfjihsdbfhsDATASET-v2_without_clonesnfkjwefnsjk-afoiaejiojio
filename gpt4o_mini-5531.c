//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 256
#define MAX_ROWS 10
#define MAX_COLS 80

// Function to generate ASCII art for a single character
void generate_ascii_art(char ch, char art[MAX_ROWS][MAX_COLS]) {
    const char *ascii_art[128][MAX_ROWS] = {
        {' ', ' ', ' ', ' '}, // Space
        {' ', ' ', ' ', ' '}, // ...
        ['A'] = {
            "   /\\   ",
            "  /  \\  ",
            " /____\\ ",
            "/      \\",
            "        ",
            "        ",
            "        ",
            "        ",
            "        ",
            "        "
        },
        ['B'] = {
            "  ____  ",
            " | __ ) ",
            " |  _ \\ ",
            " | |_) |",
            " |____/ ",
            "        ",
            "        ",
            "        ",
            "        ",
            "        "
        },
        // Add art for other letters...
        ['C'] = {
            "   ____  ",
            "  / ___| ",
            " | |     ",
            " | |___  ",
            "  \\____| ",
            "         ",
            "         ",
            "         ",
            "         ",
            "         "
        },
    };

    // If character is not defined in ascii_art, fill with blank
    if (ch < 32 || ch > 127 || ascii_art[ch][0][0] == '\0') {
        for (int i = 0; i < MAX_ROWS; i++) {
            memset(art[i], ' ', MAX_COLS);
            art[i][MAX_COLS - 1] = '\0';  // Null-terminate
        }
        return;  // Return if character is not valid
    }
    
    // Copy the ASCII art for the character into the output
    for (int i = 0; i < MAX_ROWS; i++) {
        strncpy(art[i], ascii_art[ch][i], MAX_COLS);
    }
}

// Function to display the ASCII art of a string
void display_string_ascii_art(const char *input_string) {
    char art[MAX_ROWS][MAX_COLS];
    int length = strlen(input_string);
    
    for (int row = 0; row < MAX_ROWS; row++) {
        for (int i = 0; i < length; i++) {
            generate_ascii_art(input_string[i], art);
            printf("%s ", art[row]);
        }
        printf("\n");
    }
}

// Main function to handle input and invoke ASCII art generation and display
int main() {
    char input_string[MAX_STRING_LENGTH];

    printf("Enter a string (max %d characters): ", MAX_STRING_LENGTH - 1);
    fgets(input_string, sizeof(input_string), stdin);
    input_string[strcspn(input_string, "\n")] = '\0'; // Remove newline character if present

    printf("\nASCII Art Representation:\n");
    display_string_ascii_art(input_string);

    return 0;
}