//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define ASCII_HEIGHT 7      // Height for ASCII representation
#define ASCII_WIDTH 5       // Width for each character in ASCII

// Array to hold ASCII art representations of characters
const char *asciiTable[95][ASCII_HEIGHT] = {
    {"  ##  ", " #  # ", "#    #", "######", "#    #", "#    #", "#    #"}, // A
    {"##### ", "#    #", "#    #", "##### ", "#    #", "#    #", "##### "}, // B
    {" #### ", "#    #", "#     ", "#     ", "#    #", " #### ", "      "}, // C
    {"##### ", "#    #", "#    #", "#    #", "#    #", "#    #", "##### "}, // D
    {"######", "#     ", "##### ", "#     ", "#     ", "######", "      "}, // E
    {"######", "#     ", "##### ", "#     ", "#     ", "#     ", "      "}, // F
    {" #### ", "#    #", "#     ", "#   ##", "#    #", " #### ", "      "}, // G
    {"#    #", "#    #", "######", "#    #", "#    #", "#    #", "      "}, // H
    {"  ### ", "   #  ", "   #  ", "   #  ", "   #  ", "   #  ", "  ### "}, // I
    {"    # ", "    # ", "    # ", "#   # ", "## ## ", " # #  ", "      "}, // J
    {"#    #", "#  # #", "##### ", "#  # #", "#    #", "      ", "      "}, // K
    {"#     ", "#     ", "#     ", "#     ", "#     ", "#     ", "######"}, // L
    {"#    #", "##  ##", "# ## #", "#    #", "#    #", "#    #", "      "}, // M
    {"#    #", "##   #", "# #  #", "#  # #", "#    #", "#    #", "      "}, // N
    {" #### ", "#    #", "#    #", "#    #", "#    #", " #### ", "      "}, // O
    {"##### ", "#    #", "#    #", "##### ", "#     ", "#     ", "      "}, // P
    {" #### ", "#    #", "#    #", "#    #", "#   # ", " ## # ", "      "}, // Q
    {"##### ", "#    #", "#    #", "##### ", "#  #  ", "#   # ", "      "}, // R
    {" #### ", "#    #", "#     ", " #### ", "     #", " #### ", "      "}, // S
    {"######", "   #  ", "   #  ", "   #  ", "   #  ", "   #  ", "       "}, // T
    {"#    #", "#    #", "#    #", "#    #", "#    #", " #### ", "      "}, // U
    {"#    #", "#    #", "#    #", " #  # ", "  ##  ", "      ", "      "}, // V
    {"#    #", "#    #", "# ## #", "##  ##", "#    #", "#    #", "      "}, // W
    {"#    #", "#  # #", " #####", "#  # #", "#    #", "      ", "      "}, // X
    {"##### ", "   #  ", "   #  ", "   #  ", "   #  ", "   #  ", "      "}, // Y
    {"######", "    # ", "   #  ", "  #   ", " #    ", "######", "      "}  // Z
};

// Function to convert a character to its corresponding ASCII art representation
void convertCharToAscii(char input, char asciiArt[ASCII_HEIGHT][ASCII_WIDTH]) {
    if (input >= 'A' && input <= 'Z') {
        int index = input - 'A';
        for (int i = 0; i < ASCII_HEIGHT; i++) {
            strcpy(asciiArt[i], asciiTable[index][i]);
        }
    } else if (input >= 'a' && input <= 'z') {
        int index = input - 'a';
        for (int i = 0; i < ASCII_HEIGHT; i++) {
            strcpy(asciiArt[i], asciiTable[index][i]);
        }
    } else if (input >= '0' && input <= '9') {
        // ASCII art for numbers can be added here if required.
        return; // For now, we ignore digits.
    } else if (input == ' ') {
        // Use space representation
        for (int i = 0; i < ASCII_HEIGHT; i++) {
            strcpy(asciiArt[i], "      ");
        }
    } else {
        // Handle unsupported characters
        for (int i = 0; i < ASCII_HEIGHT; i++) {
            strcpy(asciiArt[i], "      ");
        }
    }
}

// Function to generate ASCII art for a given string
void generateAsciiArt(char *input) {
    int len = strlen(input);
    char asciiArt[ASCII_HEIGHT][ASCII_WIDTH + 1];

    // Initialize every line of the ASCII art with spaces
    for (int i = 0; i < ASCII_HEIGHT; i++) {
        for (int j = 0; j < len * (ASCII_WIDTH + 1); j++) {
            printf(" ");
        }
        printf("\n");
    }

    // Generate ASCII art for each character in the input
    for (int i = 0; i < ASCII_HEIGHT; i++) {
        for (int j = 0; j < len; j++) {
            convertCharToAscii(input[j], asciiArt);
            printf("%s ", asciiArt[i]);
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_LEN];

    printf("Enter a string (max %d characters): ", MAX_LEN - 1);
    fgets(input, MAX_LEN, stdin);
    input[strcspn(input, "\n")] = '\0';  // Remove trailing newline

    printf("\nASCII Art Representation:\n");
    generateAsciiArt(input);
    
    return 0;
}