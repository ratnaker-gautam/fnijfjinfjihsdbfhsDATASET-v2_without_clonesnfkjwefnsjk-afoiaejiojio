//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_ART_WIDTH  80
#define ASCII_ART_HEIGHT 25

void clearScreen() {
    printf("\033[H\033[J");
}

void drawBorder() {
    printf("+%.*s+\n", ASCII_ART_WIDTH, "************************************************************************************************");
}

void printHeader() {
    printf("ASCII Art Generator\n");
    printf("Enter text to convert into ASCII art.\n");
    printf("Press 'q' to quit.\n");
    drawBorder();
}

void convertToASCIIArt(char *text) {
    int i, j;
    const char *ascii[] = {
        "   ##   ",
        "  #  #  ",
        " #    # ",
        " #    # ",
        " ###### ",
        " #    # ",
        " #    # ",
        " #    # ",
        " #    # ",
        " #    # ",
        "##    ##",
        "##    ##",
        "##    ##",
        "##    ##",
        " ##  ## ",
        "  ###   ",
        "   ##   "
    };

    // Map each character to ASCII art using simple mapping
    const char *artChars[26] = { 
        "  ##  ", " #  # ", " #  # ", " #### ", " #  # ", " #### ",
        " ##   ", " #  # ", " #    ", " #### ", "  # # ", "  ##  ",
        " #  # ", "  #   ", " #  # ", "  ### ", "          "
    };

    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            printf("%s ", artChars[text[i] - 'A']);
        } else if (text[i] >= 'a' && text[i] <= 'z') {
            printf("%s ", artChars[text[i] - 'a']);
        } else if (text[i] == ' ') {
            printf("      ");
        } else {
            printf(" ?    "); // Unknown character
        }
    }
    printf("\n");
}

int main() {
    char input[100];
    clearScreen();
    printHeader();

    while (1) {
        printf("Enter text: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "q") == 0) {
            break; // Exit the loop if user wants to quit
        }

        clearScreen();
        printHeader();
        drawBorder();
        convertToASCIIArt(input);
        drawBorder();
    }

    printf("Goodbye!\n");
    return 0;
}