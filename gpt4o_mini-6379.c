//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 100

// Morse code representations for the alphabet and numbers
const char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----." // 0-9
};

char getMorseCode(char c) {
    // Convert character to Morse code, distinguishes between letters and numbers
    if (isalpha(c)) {
        return morseCode[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morseCode[c - '0' + 26];
    }
    return NULL; // Non-alphanumeric characters are ignored
}

void convertToMorse(const char *input) {
    // Print the Morse code representation for the input string
    printf("Morse Code: ");
    for (int i = 0; i < strlen(input); i++) {
        char c = input[i];
        const char *morse = getMorseCode(c);
        if (morse) {
            printf("%s ", morse);
        } else if (c == ' ') {
            printf("/ "); // Use slash for space
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("This program converts alphabetic characters and numbers.\n");
    printf("Enter your text (up to %d characters, type 'exit' to quit):\n", MAX_INPUT - 1);
    
    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        
        // Remove new line character if present
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Convert input to Morse code
        convertToMorse(input);
    }

    return 0;
}