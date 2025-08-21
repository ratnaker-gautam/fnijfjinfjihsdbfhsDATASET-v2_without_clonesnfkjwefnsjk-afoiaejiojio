//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define Morse Code Mapping
const char* morseCode[] = {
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
    "--.."  // Z
};

void initializeMorseCodeMapping(char **charArray) {
    for (int i = 0; i < 26; i++) {
        charArray[i] = (char*) malloc(2 * sizeof(char));
        charArray[i][0] = 'A' + i;
        charArray[i][1] = '\0';
    }
}

void freeMorseCodeMapping(char **charArray) {
    for (int i = 0; i < 26; i++) {
        free(charArray[i]);
    }
}

const char* toMorse(char character) {
    if (character >= 'A' && character <= 'Z') {
        return morseCode[character - 'A'];
    } else if (character >= 'a' && character <= 'z') {
        return morseCode[character - 'a'];
    } else if (character == ' ') {
        return " "; // Represent space as an empty string
    } else {
        return ""; // Return empty for unsupported characters
    }
}

void textToMorse(const char* text) {
    for (int i = 0; i < strlen(text); i++) {
        const char* morse = toMorse(text[i]);
        if (strcmp(morse, " ") == 0) {
            printf("   "); // Add more spaces for better readability 
        } else {
            printf("%s ", morse);
        }
    }
    printf("\n");
}

int main() {
    char* originalText = "Hello World";

    printf("Original Text: %s\n", originalText);
    printf("Morse Code: ");
    
    // Convert the original text to Morse code
    textToMorse(originalText);

    // Create an array for character mapping and initialize it
    char* charArray[26];
    initializeMorseCodeMapping(charArray);

    // Free the allocated memory
    freeMorseCodeMapping(charArray);

    return 0;
}