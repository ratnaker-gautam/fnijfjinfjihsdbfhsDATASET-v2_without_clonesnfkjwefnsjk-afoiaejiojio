//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define DOT '.'
#define DASH '-'
#define SPACE ' '

const char *morseCode[] = {
    ".-",    // A
    "-...",  // B
    "-.-.",  // C
    "-..",   // D
    ".",     // E
    "..-.",  // F
    "--.",   // G
    "....",  // H
    "..",    // I
    ".---",  // J
    "-.-",   // K
    ".-..",  // L
    "--",    // M
    "-.",    // N
    "---",   // O
    ".--.",  // P
    "--.-",  // Q
    ".-.",   // R
    "...",   // S
    "-",     // T
    "..-",   // U
    "...-",  // V
    ".--",   // W
    "-..-",  // X
    "-.--",  // Y
    "--.."   // Z
};

void printMorseCode(char *input) {
    if (input == NULL) {
        return;
    }

    char *p = input;
    while (*p) {
        if ((*p >= 'A' && *p <= 'Z')) {
            printf("%s ", morseCode[*p - 'A']);
        } else if ((*p >= 'a' && *p <= 'z')) {
            printf("%s ", morseCode[*p - 'a']);
        } else if (*p == SPACE) {
            printf(" / "); // Using slashes to denote space between words
        }
        p++;
    }
    printf("\n");
}

void toUpperCase(char *str) {
    while (*str) {
        if (*str >= 'a' && *str <= 'z') {
            *str = *str - ('a' - 'A');
        }
        str++;
    }
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Morse Code Converter!\n");
    printf("Enter a message (max %d characters). Type 'exit' to quit:\n", MAX_INPUT - 1);

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("Exiting Morse Code Converter. Goodbye!\n");
            break;
        }

        toUpperCase(input); // Convert to uppercase for Morse code consistency
        printf("Morse Code: ");
        printMorseCode(input);
    }

    return 0;
}