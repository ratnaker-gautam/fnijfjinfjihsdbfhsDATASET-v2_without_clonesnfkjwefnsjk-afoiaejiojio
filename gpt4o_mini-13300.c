//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Function to convert a character to its ASCII art representation
void print_ascii_art(char c) {
    switch(c) {
        case 'A':
            printf("  /\  \n");
            printf(" /__\\ \n");
            printf("/    \\\n");
            printf("|    |\n");
            break;
        case 'B':
            printf("|\"\"\"| \n");
            printf("|    | \n");
            printf("|\"\"\"| \n");
            printf("|    | \n");
            printf("|____| \n");
            break;
        case 'C':
            printf("  __ \n");
            printf(" /  | \n");
            printf("|   | \n");
            printf(" \\__| \n");
            break;
        case 'D':
            printf("|\"\"\"| \n");
            printf("|   | \n");
            printf("|   | \n");
            printf("|___| \n");
            break;
        // Add more letters as needed
        case 'E':
            printf("|\"\"\"| \n");
            printf("|    \n");
            printf("|\"\"\"| \n");
            printf("|    \n");
            printf("|____| \n");
            break;
        case ' ':
            printf("      \n");
            break;
        // Add cases for other characters if needed
        default:
            printf("Character not supported.\n");
            break;
    }
}

// Function to convert a given string into ASCII art
void string_to_ascii_art(const char *str) {
    size_t length = strlen(str);
    for (size_t i = 0; i < length; i++) {
        print_ascii_art(str[i]);
        printf("\n");
    }
}

int main() {
    char buffer[BUFFER_SIZE];

    printf("Enter a string to convert into ASCII art (max %d characters): ", BUFFER_SIZE - 1);
    if (fgets(buffer, BUFFER_SIZE, stdin) != NULL) {
        // Remove the newline character from the input
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        printf("\nASCII Art Representation:\n\n");
        string_to_ascii_art(buffer);
    } else {
        printf("Error reading input. Ensure your input is less than %d characters.\n", BUFFER_SIZE - 1);
    }

    return 0;
}