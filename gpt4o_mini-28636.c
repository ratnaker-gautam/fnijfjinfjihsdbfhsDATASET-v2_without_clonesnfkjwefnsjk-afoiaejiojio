//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Morse Code representation for letters and numbers
const char *morseCode[] = {
    ".-",   // A
    "-...", // B
    "-.-.", // C
    "-..",  // D
    ".",    // E
    "..-.", // F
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
    "----.", // 9
    NULL    // End Marker
};

const char *getMorseCode(char c) {
    if (isalpha(c)) {
        return morseCode[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morseCode[c - '0' + 26];
    } else {
        return NULL; // Non-alphanumeric characters
    }
}

void convertToMorse(const char *text) {
    printf("Morse Code:\n");
    for (int i = 0; text[i] != '\0'; i++) {
        const char *morse = getMorseCode(text[i]);
        if (morse) {
            printf("%s ", morse);
        } else if (text[i] == ' ') {
            printf("/ "); // Indicate space in Morse
        }
    }
    printf("\n");
}

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Enter text to convert to Morse code (max %d characters): ", MAX_INPUT_LENGTH - 1);
    if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove trailing newline character, if present
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }

        convertToMorse(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    return 0;
}