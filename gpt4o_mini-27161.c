//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256

// Morse code representation for each letter and digit
const char *morseCode[] = {
    ".-",   // A
    "-...", // B
    "-.-.", // C
    "-..",  // D
    ".",    // E
    "..-. ", // F
    "--.",  // G
    "....", // H
    "..",   // I
    ".---", // J
    "-.-",  // K
    ".-..", // L
    "--",   // M
    "-.",   // N
    "---",  // O
    ".--.", // P
    "--.-", // Q
    ".-.",  // R
    "...",  // S
    "-",    // T
    "..-",  // U
    "...-", // V
    ".--",  // W
    "-..-", // X
    "-.--", // Y
    "--..", // Z
    "-----", // 0
    ".----", // 1
    "..---", // 2
    "...--", // 3
    "....-", // 4
    ".....", // 5
    "-....", // 6
    "--...", // 7
    "---..", // 8
    "----."  // 9
};

char toUpper(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - ('a' - 'A');
    }
    return c;
}

void textToMorse(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        char c = toUpper(input[i]);

        if (c >= 'A' && c <= 'Z') {
            printf("%s ", morseCode[c - 'A']);
        } else if (c >= '0' && c <= '9') {
            printf("%s ", morseCode[c - '0' + 26]);
        } else if (c == ' ') {
            printf(" / ");  // Use '/' for space
        }
        // Here you can add more characters like punctuation if needed.
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Morse Code Converter!\n");
    printf("Enter the text (max %d characters, type 'exit' to quit):\n", MAX_INPUT - 1);

    while (1) {
        printf("Input: ");
        fgets(input, MAX_INPUT, stdin);

        // Remove newline from input
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        printf("Morse Code: ");
        textToMorse(input);
    }

    return 0;
}