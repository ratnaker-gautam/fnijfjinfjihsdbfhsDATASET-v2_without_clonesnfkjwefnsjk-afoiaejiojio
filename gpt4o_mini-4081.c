//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 1000
#define MAX_ASCII_ART_LENGTH 7

void convertToASCIIArt(char *input) {
    const char *asciiArtMap[26][MAX_ASCII_ART_LENGTH] = {
        {"  ##    ", " #  #   ", " ####   ", "#    #  ", "#    #  ", "#    #  ", "        "}, // A
        {" #####  ", "#    #  ", "#####   ", "#    #  ", " #####  ", "        ", "        "}, // B
        {"  ####  ", " #    # ", " #      ", " #    # ", "  ####  ", "        ", "        "}, // C
        {" #####  ", "#    #  ", "#    #  ", "#    #  ", " #####  ", "        ", "        "}, // D
        {" ###### ", "#       ", "#####   ", "#       ", "####### ", "        ", "        "}, // E
        {" ###### ", "#       ", "#####   ", "#       ", "#       ", "        ", "        "}, // F
        {"  ####  ", "#       ", "#   ### ", "#    #  ", " ####   ", "        ", "        "}, // G
        {"#    #  ", "#    #  ", "######  ", "#    #  ", "#    #  ", "        ", "        "}, // H
        {"  ####  ", "   ##   ", "   ##   ", "   ##   ", "  ####  ", "        ", "        "}, // I
        {"    ### ", "     #  ", "     #  ", "     #  ", "    ##  ", "        ", "        "}, // J
        {"#    #  ", "#  #    ", "##      ", "#  #    ", "#    #  ", "        ", "        "}, // K
        {"#       ", "#       ", "#       ", "#       ", "####### ", "        ", "        "}, // L
        {"#    #  ", "##  ##  ", "# ## #  ", "#    #  ", "#    #  ", "        ", "        "}, // M
        {"#    #  ", "##   #  ", "#    #  ", "#    #  ", "#    #  ", "        ", "        "}, // N
        {"  ###   ", " #   #  ", " #   #  ", " #   #  ", "  ###   ", "        ", "        "}, // O
        {"#####   ", "#    #  ", "#####   ", "#       ", "#       ", "        ", "        "}, // P
        {"  ####  ", " #   #  ", " #   #  ", " #  ##  ", "  ####   ", "        ", "        "}, // Q
        {"######  ", "#    #  ", "#####   ", "#  #    ", "#   #   ", "        ", "        "}, // R
        {"  ##### ", " #      ", " #####  ", "     #  ", " #####  ", "        ", "        "}, // S
        {"######  ", "   ##   ", "   ##   ", "   ##   ", "   ##   ", "        ", "        "}, // T
        {"#    #  ", "#    #  ", "#    #  ", "#    #  ", " ####   ", "        ", "        "}, // U
        {"#    #  ", "#    #  ", "#    #  ", " #  #   ", "  ##    ", "        ", "        "}, // V
        {"#    #  ", "#    #  ", "# ## #  ", "##  ##  ", "#    #  ", "        ", "        "}, // W
        {"#    #  ", " #  #   ", "  ##    ", " #  #   ", "#    #  ", "        ", "        "}, // X
        {"#     # ", " #   #  ", "  ###   ", "     #  ", "     #  ", "        ", "        "}, // Y
        {"######  ", "     #  ", "    #   ", "   #    ", "######  ", "        ", "        "}  // Z
    };

    for (int i = 0; input[i] != '\0'; i++) {
        char ch = input[i];
        if (ch >= 'A' && ch <= 'Z') {
            int index = ch - 'A';
            for (int j = 0; j < MAX_ASCII_ART_LENGTH; j++) {
                printf("%s", asciiArtMap[index][j]);
                if (j < MAX_ASCII_ART_LENGTH - 1) {
                    printf("\n");
                }
            }
            printf("\n\n");
        } else if (ch == ' ') {
            for (int j = 0; j < MAX_ASCII_ART_LENGTH; j++) {
                printf("        \n");
            }
            printf("\n\n");
        }
    }
}

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

int main() {
    char input[MAX_STRING_LENGTH];

    printf("Enter up to %d characters (only A-Z): ", MAX_STRING_LENGTH);
    fgets(input, MAX_STRING_LENGTH, stdin);

    input[strcspn(input, "\n")] = 0; // Remove newline character

    toUpperCase(input);
    
    printf("\nASCII Art:\n");
    convertToASCIIArt(input);

    return 0;
}