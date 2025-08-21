//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ASCII_HEIGHT 10
#define ALPHABET_LENGTH 52

// ASCII art representations for A-Z and a-z
const char *alphabetAscii[ALPHABET_LENGTH][MAX_ASCII_HEIGHT] = {
    // A-Z
    {
        "    /\\    ",
        "   /  \\   ",
        "  / /\\ \\  ",
        " /_/  \\_\\ ",
        "/_/\\__/\\_\\",
        "  /\\  /\\  ",
        " /  \\/  \\ ",
        "/_/\\__/\\_\\"
    },
    // B-Z...
    {
        " ____     ",
        "| __ )    ",
        "|  _ \\    ",
        "| |_) |   ",
        "|____/    ",
        "          ",
        "          ",
        "          "
    },
    // Continue for C-Z...
    {
        // Placeholder for other letters,
        // Fill with ASCII art representations (to be developed)
        "          ", // C
        "          ", // D
        "          ", // E
        "          ", // F
        "          ", // G
        "          ", // H
        "          ", // I
        "          ", // J
        "          ", // K
        "          "  // L
    },
    {
        "          ", // M
        "          ", // N
        "          ", // O
        "          ", // P
        "          ", // Q
        "          ", // R
        "          ", // S
        "          ", // T
        "          ", // U
        "          "  // V
    },
    {
        "          ", // W
        "          ", // X
        "          ", // Y
        "          ", // Z
    },
    // a-z
    {
        "          ", // a
        "          ", // b
        "          ", // c
        "          ", // d
        "          ", // e
        "          ", // f
        "          ", // g
        "          ", // h
        "          ", // i
        "          "  // j
    },
    {
        "          ", // k
        "          ", // l
        "          ", // m
        "          ", // n
        "          ", // o
        "          ", // p
        "          ", // q
        "          ", // r
        "          ", // s
        "          "  // t
    },
    {
        "          ", // u
        "          ", // v
        "          ", // w
        "          ", // x
        "          ", // y
        "          "  // z
    }
};

void printAsciiArt(const char* input) {
    char ch;
    int index;
    for (int row = 0; row < MAX_ASCII_HEIGHT; row++) {
        for (int i = 0; i < strlen(input); i++) {
            ch = input[i];
            // Determine the index for uppercase and lowercase letters
            if (ch >= 'A' && ch <= 'Z') {
                index = ch - 'A'; // Uppercase A-Z
            } else if (ch >= 'a' && ch <= 'z') {
                index = ch - 'a' + 26; // Lowercase a-z
            } else {
                index = 0; // Handle non-alphabet characters (print nothing)
            }
            // Print the row of the current character
            printf("%s  ", alphabetAscii[index][row]);
        }
        printf("\n");
    }
}

int main(int argc, char* argv[]) {
    char input[MAX_INPUT_SIZE];

    printf("----- ASCII Art Generator -----\n");
    printf("Enter text to convert to ASCII art: ");
    if (fgets(input, MAX_INPUT_SIZE, stdin) != NULL) {
        input[strcspn(input, "\n")] = 0; // Remove trailing newline
        printAsciiArt(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    printf("----- End of ASCII Art -----\n");
    return 0;
}