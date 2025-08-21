//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 36

const char* morseCode[ALPHABET_SIZE] = {
    ".-", // A
    "-...", // B
    "-.-.", // C
    "-..", // D
    ".", // E
    "..-.", // F
    "--.", // G
    "....", // H
    "..", // I
    ".---", // J
    "-.-", // K
    ".-..", // L
    "--", // M
    "-.", // N
    "---", // O
    ".--.", // P
    "--.-", // Q
    ".-.", // R
    "...", // S
    "-", // T
    "..-", // U
    "...-", // V
    ".--", // W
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
    "----." // 9
};

void textToMorse(const char *text) {
    for(int i = 0; text[i] != '\0'; i++) {
        char ch = toupper(text[i]);
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morseCode[ch - 'A']);
        } else if (ch >= '0' && ch <= '9') {
            printf("%s ", morseCode[ch - '0' + 26]);
        } else if (ch == ' ') {
            printf("/ "); // Slash represents a space between words
        }
    }
    printf("\n");
}

int main() {
    char inputText[256];
    printf("Enter text to convert to Morse code: ");
    fgets(inputText, sizeof(inputText), stdin);
    inputText[strcspn(inputText, "\n")] = 0; // Remove newline character
    textToMorse(inputText);
    return 0;
}