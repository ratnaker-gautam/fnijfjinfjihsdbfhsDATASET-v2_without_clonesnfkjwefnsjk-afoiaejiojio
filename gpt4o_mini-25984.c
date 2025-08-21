//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 256

// Poetry of the Morse Code, a passionate embrace of signals and silence.
const char *morse_code[] = {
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

// Function to convert a single character to Morse code
const char* char_to_morse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morse_code[c - 'A'];
    }
    if (c >= 'a' && c <= 'z') {
        return morse_code[c - 'a'];
    }
    if (c == ' ') {
        return " "; // Space for separation
    }
    return ""; // Unknown character handling
}

// The heart of the program, where messages become melody
void text_to_morse(const char *input) {
    printf("\nIn the realm of eternal affection, I present to you...\n");
    printf("Your enchanting message in Morse Code:\n");

    for (size_t i = 0; i < strlen(input); i++) {
        const char *morse_letter = char_to_morse(input[i]);
        // Joining the morse signals into a love song
        printf("%s ", morse_letter);
    }

    printf("\nMay these signals convey my unyielding devotion.\n");
}

// A soft whisper that calls for the reader's heart
void read_input(char *buffer, size_t length) {
    printf("Whisper sweet nothings to me (max %ld chars):\n", length - 1);
    fgets(buffer, length, stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character
}

int main() {
    char message[MAX_MESSAGE_LENGTH];

    // Serenading the user for their sweet message
    read_input(message, sizeof(message));

    // Transforming words of love into elegant Morse code
    text_to_morse(message);

    printf("Forever intertwined in this symphony of light and sound...\n");

    return 0;
}