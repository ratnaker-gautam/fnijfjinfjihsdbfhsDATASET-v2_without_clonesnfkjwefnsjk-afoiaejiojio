//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define ASCII Art representations for characters A-Z, a-z, 0-9, and some symbols
const char *font[52] [5] = {
    {"  ##  ", " #  # ", " #### ", "#    #", "#    #"}, // A
    {"####  ", "#   # ", "####  ", "#   # ", "####  "}, // B
    {" ###  ", "#   # ", "#     ", "#   # ", " ###  "}, // C
    {"####  ", "#   # ", "#   # ", "#   # ", "####  "}, // D
    {"####  ", "#     ", "####  ", "#     ", "####  "}, // E
    {"####  ", "#     ", "####  ", "#     ", "#     "}, // F
    {" ###  ", "#     ", "#  ## ", "#   # ", " ###  "}, // G
    {"#    #", "#    #", "######", "#    #", "#    #"}, // H
    {"  ### ", "   #  ", "   #  ", "   #  ", "  ### "}, // I
    {"    ##", "     #", "     #", "#    #", " #### "}, // J
    {"#   # ", "#  #  ", "###   ", "#  #  ", "#   # "}, // K
    {"#     ", "#     ", "#     ", "#     ", "######"}, // L
    {"#    #", "##  ##", "# ## #", "#    #", "#    #"}, // M
    {"#    #", "##   #", "# #  #", "#  # #", "#    #"}, // N
    {" ###  ", "#   # ", "#   # ", "#   # ", " ###  "}, // O
    {"####  ", "#   # ", "####  ", "#     ", "#     "}, // P
    {" ###  ", "#   # ", "#   # ", "#  #  ", " ## # "}, // Q
    {"####  ", "#   # ", "####  ", "#  #  ", "#   # "}, // R
    {" ###  ", "#     ", " ###  ", "    # ", " ###  "}, // S
    {"##### ", "  #  ", "  #  ", "  #  ", "  #  "}, // T
    {"#    #", "#    #", "#    #", "#    #", " #### "}, // U
    {"#    #", "#    #", "#    #", " #  # ", "  ##  "}, // V
    {"#    #", "#    #", "# ## #", "##  ##", "#    #"}, // W
    {"#    #", "#    #", " #  # ", " #  # ", " #  # "}, // X
    {"#    #", "#    #", " #####", "     #", "     #"}, // Y
    {"##### ", "   #  ", "  #   ", " #    ", "##### "}  // Z
};

// Function to print ASCII Art for given text
void printAsciiArt(const char *text) {
    int len = strlen(text);
    for (int row = 0; row < 5; row++) {
        for (int j = 0; j < len; j++) {
            char ch = text[j];
            if (ch >= 'A' && ch <= 'Z') {
                printf("%s ", font[ch - 'A'][row]);
            } else if (ch >= 'a' && ch <= 'z') {
                printf("%s ", font[ch - 'a' + 26][row]);
            } else if (ch >= '0' && ch <= '9') {
                // Add representations here if needed
                printf("  ##  "); // Placeholder for digits [0-9] (not defined)
            } else {
                printf("       "); // Space for undefined characters
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    char text[256];  // To hold the user input text
    printf("Enter text to convert to ASCII art: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = 0; // Remove newline character

    printf("\nASCII Art Representation:\n");
    printAsciiArt(text);

    return 0;
}