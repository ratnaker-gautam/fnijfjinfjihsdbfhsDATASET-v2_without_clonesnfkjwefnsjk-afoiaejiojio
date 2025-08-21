//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Reference array for Morse code representation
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
    "--..",  // Z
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
    " "      // space
};

// Function to convert a single character to Morse code
const char* charToMorse(char c) {
    c = toupper(c); // Convert character to uppercase to simplify mapping
    if (c >= 'A' && c <= 'Z') {
        return morseCode[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morseCode[c - '0' + 26]; // Numbers are in 26-35 range
    } else if (c == ' ') {
        return morseCode[36]; // Assigning space to 36th index
    }
    return ""; // Return empty for unsupported characters
}

// Function to convert a string to Morse code
void stringToMorse(const char *input, char *output) {
    size_t len = strlen(input);
    output[0] = '\0'; // Initialize output string
    
    for (size_t i = 0; i < len; i++) {
        const char* morseChar = charToMorse(input[i]);
        if (i > 0 && morseChar[0] != '\0') {
            strcat(output, " "); // Add space between Morse code characters
        }
        strcat(output, morseChar); // Add Morse code of the character
    }
}

// Main function
int main() {
    char inputString[256];
    char morseOutput[1024];

    printf("Enter a string to convert to Morse Code: ");
    if (fgets(inputString, sizeof(inputString), stdin) != NULL) {
        // Remove newline character if present
        inputString[strcspn(inputString, "\n")] = '\0';
        
        stringToMorse(inputString, morseOutput);

        printf("Morse Code: %s\n", morseOutput);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}