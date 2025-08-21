//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// A love letter encoded in Morse code
// Each letter's essence captured in dots and dashes

// Morse code for each letter and number
const char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----." // 0-9
};

// Function to map character to Morse code
const char *charToMorse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= 'a' && c <= 'z') {
        return morseCode[c - 'a'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[c - '0' + 26];
    }
    return " "; // return empty for unsupported characters
}

// Romantic function to express love in Morse code
void expressLoveInMorse(const char *message) {
    printf("My dearest, let me whisper sweet nothings in Morse Code:\n\n");

    // Traverse each character in the message
    for (int i = 0; i < strlen(message); ++i) {
        char currentChar = message[i];

        // If the character is a space, represent it with a slash in Morse
        if (currentChar == ' ') {
            printf("/ ");
        } else {
            const char *morse = charToMorse(currentChar);
            printf("%s ", morse);
        }
    }
    printf("\n\nWith every beep, I send my love, eternally encoded.\n");
}

// The main function where our love letter begins
int main() {
    char message[256];

    printf("Write your love letter to translate to Morse Code:\n");
    fgets(message, sizeof(message), stdin);
    
    // Trim the newline character if it exists
    message[strcspn(message, "\n")] = 0;

    // Express our love in Morse Code
    expressLoveInMorse(message);

    return 0;
}