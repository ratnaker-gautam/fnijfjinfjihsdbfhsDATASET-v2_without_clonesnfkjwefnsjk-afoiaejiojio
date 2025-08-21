//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024

// Morse Code Mapping for A-Z and 0-9
const char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", // 0-4
    ".....", "-....", "--...", "---..", "----."  // 5-9
};

char* toMorse(char *text) {
    static char morseOutput[MAX_TEXT_LENGTH * 6]; // max 5 chars for morse, space for separator
    int index, outputIndex = 0;
    char currentChar;

    memset(morseOutput, 0, sizeof(morseOutput)); // Clear output buffer

    for (int i = 0; text[i] != '\0'; i++) {
        currentChar = toupper(text[i]);

        if (currentChar >= 'A' && currentChar <= 'Z') {
            index = currentChar - 'A';
            outputIndex += sprintf(&morseOutput[outputIndex], "%s ", morseCode[index]);
        } else if (currentChar >= '0' && currentChar <= '9') {
            index = currentChar - '0' + 26;
            outputIndex += sprintf(&morseOutput[outputIndex], "%s ", morseCode[index]);
        } else if (currentChar == ' ') {
            outputIndex += sprintf(&morseOutput[outputIndex], "  "); // Add extra space for word separation
        }
    }

    return morseOutput;
}

void printMorse(const char *morse) {
    printf("Morse Code: %s\n", morse);
}

void inputText(char *text) {
    printf("Enter text (MAX %d characters): ", MAX_TEXT_LENGTH - 1);
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Remove newline character if present
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char *morse;

    printf("Welcome to the Morse Code Converter!\n");
    inputText(text);
    morse = toMorse(text);
    printMorse(morse);

    return 0;
}