//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_WIDTH 70
#define ASCII_HEIGHT 20
#define MAX_INPUT_SIZE 256

char *getAsciiArt(char input_char) {
    switch (input_char) {
        case 'A': return "    A    \n   A A   \n  AAAAA  \n A     A \nA       A\n";
        case 'B': return "BBBBB   \nB    B  \nBBBBB   \nB    B  \nBBBBB   \n";
        case 'C': return " CCCCC \nC      \nC      \nC      \n CCCCC \n";
        // Add more characters as needed...
        case ' ': return "          \n          \n          \n          \n          \n"; // Space
        default: return "? \n"; // For unsupported characters
    }
}

void generateAsciiArt(const char *input) {
    int i;
    for (i = 0; i < strlen(input); i++) {
        char *art = getAsciiArt(input[i]);
        printf("%s", art);
    }
}

void paranoidScan(char *buffer, size_t size) {
    if (size <= 1) {
        fprintf(stderr, "Input buffer is too small!\n");
        exit(EXIT_FAILURE);
    }
    printf("Enter your text (up to %lu characters): \n", size - 1);
    
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove the newline

    if (strlen(buffer) == 0) {
        fprintf(stderr, "No input detected!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < strlen(buffer); i++) {
        if (buffer[i] < 32 || buffer[i] > 126) { // ASCII printable range
            fprintf(stderr, "Non-printable character detected at index %d: '%c'!\n", i, buffer[i]);
            exit(EXIT_FAILURE);
        }
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    paranoidScan(input, sizeof(input));
    
    printf("\nGenerating ASCII Art for: %s\n", input);
    generateAsciiArt(input);

    return 0;
}