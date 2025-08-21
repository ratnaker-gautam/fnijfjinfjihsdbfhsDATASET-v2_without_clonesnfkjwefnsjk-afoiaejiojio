//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 50
#define CHARSET_SIZE 95 // From ' ' (space) to '~'

const char* charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 !\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";

void print_ascii_art(char* text) {
    // Convert characters to ASCII art representation
    char art[MAX_HEIGHT][MAX_WIDTH];
    size_t text_length = strlen(text);
    
    // Initializing the art array with spaces
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH; j++) {
            art[i][j] = ' ';
        }
    }

    // Basic ASCII representation - just a placeholder for demonstration
    int start_row = 0;
    int start_col = 0;

    for(size_t i = 0; i < text_length; i++) {
        char ch = text[i];
        if (ch < ' ' || ch > '~') continue; // Ignore non printable characters
        int index = ch - ' ';
        
        // Create a large representation for characters as lines of '"<char>" line'
        if (start_col + 7 < MAX_WIDTH) {
            snprintf(&art[start_row][start_col], 8, "[%c]", ch);
            start_col += 8; // Move to the next column with spacing
        } else {
            start_row++;
            start_col = 0; // Reset to the first column
            if (start_row >= MAX_HEIGHT) break; // Avoid overflow
            snprintf(&art[start_row][start_col], 8, "[%c]", ch);
            start_col += 8;
        }
    }

    // Print the ASCII art
    for (int i = 0; i <= start_row; i++) {
        printf("%.*s\n", MAX_WIDTH, art[i]);
    }
}

void read_input() {
    char buffer[256];
    
    printf("Enter text to convert to ASCII art: ");
    if (fgets(buffer, sizeof(buffer), stdin)) {
        // Remove newline character if present
        buffer[strcspn(buffer, "\n")] = 0;
        print_ascii_art(buffer);
    } else {
        printf("Failed to read input.\n");
    }
}

int main() {
    printf("Welcome to the ASCII Art Generator!\n");
    read_input();
    return 0;
}