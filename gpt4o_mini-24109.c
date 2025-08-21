//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100
#define ASCII_ART_WIDTH 8
#define ASCII_ART_HEIGHT 6

// Define a character set for ASCII art representation
const char *asciiArtCharset[26][ASCII_ART_HEIGHT] = {
    // A
    { "  ##  ", " #  # ", " #  # ", "######", "#    #", "#    #" },
    // B
    { "##### ", "#    #", "##### ", "#    #", "#    #", "##### " },
    // C
    { " #####", "#     ", "#     ", "#     ", "#     ", " #####"},
    // D
    { "##### ", "#    #", "#    #", "#    #", "#    #", "##### " },
    // E
    { "##### ", "#     ", "##### ", "#     ", "#     ", "##### " },
    // F
    { "##### ", "#     ", "##### ", "#     ", "#     ", "#     " },
    // G
    { " #####", "#     ", "#  ###", "#    #", "#    #", " #####"},
    // H
    { "#    #", "#    #", "######", "#    #", "#    #", "#    #" },
    // I
    { " #####", "  #   ", "  #   ", "  #   ", "  #   ", " #####"},
    // J
    { "  #####", "     # ", "     # ", "#    # ", "#    # ", " ####  "},
    // K
    { "#   # ", "#  #  ", "####  ", "#  #  ", "#   # ", "#    #" },
    // L
    { "#     ", "#     ", "#     ", "#     ", "#     ", "##### " },
    // M
    { "#    #", "##  ##", "# ## #", "#    #", "#    #", "#    #" },
    // N
    { "#    #", "##   #", "# #  #", "#  # #", "#   ##", "#    #" },
    // O
    { " #####", "#    #", "#    #", "#    #", "#    #", " #####"},
    // P
    { "##### ", "#    #", "##### ", "#     ", "#     ", "#     " },
    // Q
    { " #####", "#    #", "#    #", "#  # #", " ## # ", "    # "},
    // R
    { "##### ", "#    #", "##### ", "#   # ", "#    #", "#     #" },
    // S
    { " #####", "#     ", "#     ", " #####", "      #", " #####"},
    // T
    { "######", "  #   ", "  #   ", "  #   ", "  #   ", "  #   "},
    // U
    { "#    #", "#    #", "#    #", "#    #", "#    #", " #####"},
    // V
    { "#    #", "#    #", "#    #", " #  # ", "  ##  ", "      "},
    // W
    { "#    #", "#    #", "#  # #", "##  ##", "#    #", "#    #" },
    // X
    { "#    #", " #  # ", "  ##  ", " #  # ", "#    #", "      "},
    // Y
    { "#    #", "#    #", " #  # ", "  ##  ", "  ##  ", "  ##  "},
    // Z
    { "######", "    # ", "   #  ", "  #   ", " #    ", "######"}
};

void printAsciiArt(char *input) {
    int i, j, k;
    // Loop through each character in the input
    for (j = 0; j < ASCII_ART_HEIGHT; j++) {
        for (i = 0; i < strlen(input); i++) {
            char ch = toupper(input[i]);
            if (ch >= 'A' && ch <= 'Z') {
                // Print the ASCII art for the character
                printf("%s ", asciiArtCharset[ch - 'A'][j]);
            } else {
                // Print space for unsupported characters
                printf("       ");
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    // Welcome message
    printf("Welcome to the ASCII Art Generator!\n");
    printf("Please enter a string (A-Z): ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    
    // Remove newline character from input
    input[strcspn(input, "\n")] = 0;

    // Print the ASCII Art
    printAsciiArt(input);

    return 0;
}