//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define DOT '.'
#define DASH '-'
#define SPACE ' '

const char* morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--.."
};

void toMorse(const char* text) {
    while (*text) {
        char ch = toupper(*text);
        
        // Check for alphabetical character
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morseCode[ch - 'A']);
        }
        // Check for space
        else if (ch == SPACE) {
            printf("/ "); // Representing space between words
        }
        // to handle any other character gracefully
        else {
            printf("? "); // Unknown character
        }
        text++;
    }
    printf("\n");
}

void printInstructions() {
    printf("Welcome to the Magical Morse Code Converter!\n");
    printf("Enter text (letters and spaces only). Type 'exit' to gracefully leave:\n");
}

int main() {
    char input[100];

    printInstructions();

    while (1) {
        printf("Your text: ");
        fgets(input, sizeof(input), stdin);

        // Remove the newline character from input if exists
        input[strcspn(input, "\n")] = 0;

        // Check for exit condition
        if (strcasecmp(input, "exit") == 0) {
            printf("Thank you for playing! Farewell!\n");
            break;
        }

        printf("In Morse Code: ");
        toMorse(input);
    }

    return 0;
}