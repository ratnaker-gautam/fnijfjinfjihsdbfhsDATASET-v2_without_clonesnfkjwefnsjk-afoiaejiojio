//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_WIDTH  8
#define ASCII_HEIGHT 8

const char *asciiArt[128][ASCII_HEIGHT] = {
    ['A'] = {
        "    ####    ",
        "   #    #   ",
        "  #      #  ",
        "  ########  ",
        "  #      #  ",
        "  #      #  ",
        "  #      #  ",
        "  #      #  "
    },
    ['B'] = {
        "  ########   ",
        "  #      #   ",
        "  #      #   ",
        "  ########   ",
        "  #      #   ",
        "  #      #   ",
        "  ########   ",
        "             "
    },
    ['C'] = {
        "    #######   ",
        "  ###         ",
        " #            ",
        " #            ",
        " #            ",
        "  ###         ",
        "    #######   ",
        "              "
    },
    ['D'] = {
        "  ########    ",
        "  #      #    ",
        "  #      #    ",
        "  #      #    ",
        "  #      #    ",
        "  #      #    ",
        "  ########    ",
        "               "
    },
    ['E'] = {
        "  ########   ",
        "  #          ",
        "  #          ",
        "  #######    ",
        "  #          ",
        "  #          ",
        "  ########    ",
        "              "
    },
    // Add more ASCII characters here.
};

void generateAsciiArt(const char *input) {
    size_t len = strlen(input);
    
    // Print each line of ASCII art for each character
    for (int row = 0; row < ASCII_HEIGHT; ++row) {
        for (size_t i = 0; i < len; ++i) {
            char ch = input[i];
            if (ch < 0 || ch > 127) {
                ch = '?'; // unknown char
            }
            printf("%s", asciiArt[ch][row]); // Print row-wise ASCII art
        }
        printf("\n"); // Move to the next line after printing all characters
    }
}

int main() {
    char input[100];

    printf("Enter a string to convert to ASCII art (max 99 characters): ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove trailing newline if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Generate ASCII art for the input string
        generateAsciiArt(input);
    } else {
        printf("Input error, please try again.\n");
    }

    return 0;
}