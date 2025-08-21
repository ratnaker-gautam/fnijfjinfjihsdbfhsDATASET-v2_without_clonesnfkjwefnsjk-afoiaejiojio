//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

#define MAX_TEXT_LENGTH 256
#define ASCII_HEIGHT 8

void print_h(char *text);
void print_e(char *text);
void print_l(char *text);
void print_o(char *text);
void print_space(void);
void print_ascii_art(char *text);

char ascii_letters[26][ASCII_HEIGHT][6] = {
    // H
    {
        "H   H",
        "H   H",
        "H   H",
        "HHHHH",
        "H   H",
        "H   H",
        "H   H",
        "H   H"
    },
    // E
    {
        "EEEEE",
        "E    ",
        "E    ",
        "EEEEE",
        "E    ",
        "E    ",
        "EEEEE",
        "     "
    },
    // L
    {
        "L     ",
        "L     ",
        "L     ",
        "L     ",
        "L     ",
        "L     ",
        "LLLLL ",
        "      "
    },
    // O
    {
        " OOO ",
        "O   O",
        "O   O",
        "O   O",
        "O   O",
        "O   O",
        " OOO ",
        "     "
    },
    // Space
    {
        "     ",
        "     ",
        "     ",
        "     ",
        "     ",
        "     ",
        "     ",
        "     "
    }
};

void print_ascii_art(char *text) {
    for (int row = 0; row < ASCII_HEIGHT; row++) {
        for (int i = 0; text[i] != '\0'; i++) {
            if (text[i] >= 'A' && text[i] <= 'Z') {
                printf("%s ", ascii_letters[text[i] - 'A'][row]);
            } else if (text[i] >= 'a' && text[i] <= 'z') {
                printf("%s ", ascii_letters[text[i] - 'a'][row]);
            } else if (text[i] == ' ') {
                print_space();
            }
        }
        printf("\n");
    }
}

void print_space(void) {
    printf("      ");
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Welcome to Sherlock Holmes' ASCII Art Generator.\n");
    printf("Please enter the text you wish to convert to ASCII art (up to 255 characters):\n");
    
    // Input text
    fgets(text, MAX_TEXT_LENGTH, stdin);
    
    // Remove newline character
    text[strcspn(text, "\n")] = '\0';

    // Convert to ASCII art
    printf("\nYour ASCII Art:\n\n");
    
    print_ascii_art(text);
    
    printf("\nA marvelous display, wouldn't you agree, Watson?\n");
    return 0;
}