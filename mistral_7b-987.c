//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Alien Symbols and their Earthly Equivalents
const char *aliens[] = {
    ".-",       // A
    "--.",      // B
    "-...",     // C
    "-.-.",     // D
    "-..",      // E
    ".",        // F
    "..-.",     // G
    "--",       // H
    "....",     // I
    "..",       // J
    ".---",     // K
    "-.-",      // L
    ".-..",     // M
    "--.",      // N
    "-.",       // O
    "---",      // P
    ".--.",     // Q
    "--.-",     // R
    ".-.",      // S
    "...",      // T
    "-",        // U
    "..-",      // V
    "...-",     // W
    ".--",      // X
    "--..",     // Y
    "-----"     // Z
};

// Function to translate a single character from Alien to Earthly
char translate_char(char c) {
    int index = c - 'A';
    if (index < 0 || index > 25) {
        return '_';
    }
    return aliens[index][0];
}

// Function to translate a whole Alien message to Earthly
void translate_message(const char *alien_message, int length) {
    int i;
    for (i = 0; i < length; i++) {
        putchar(translate_char((char)alien_message[i]));
        if (i < length - 1) {
            putchar(' ');
        }
    }
    putchar('\n');
}

// Main function to read Alien message from user and translate it
int main() {
    char alien_message[101];
    int length;

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter your Alien message (max length 100 characters): ");
    fgets(alien_message, sizeof(alien_message), stdin);

    // Remove the newline character from the input
    length = strlen(alien_message);
    if (length > 0 && alien_message[length - 1] == '\n') {
        alien_message[length - 1] = '\0';
        length--;
    }

    printf("Alien message: %s\n", alien_message);
    printf("Translating Alien message to Earthly...\n");

    translate_message(alien_message, length);

    return EXIT_SUCCESS;
}