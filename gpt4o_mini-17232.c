//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Morse code representation for each character
const char* morse_code[] = {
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
    "/",     // Space
};

void to_morse(char *input, char *output) {
    char *ptr = output;

    while (*input) {
        if ((*input >= 'A' && *input <= 'Z') || (*input >= 'a' && *input <= 'z')) {
            // Convert to uppercase for uniformity
            char upper_char = (*input >= 'a') ? *input - 32 : *input;
            int index = upper_char - 'A'; // Find index for letters
            strcpy(ptr, morse_code[index]);
            ptr += strlen(morse_code[index]);
        } else if (*input >= '0' && *input <= '9') {
            int index = *input - '0' + 26; // Find index for numbers
            strcpy(ptr, morse_code[index]);
            ptr += strlen(morse_code[index]);
        } else if (*input == ' ') {
            strcpy(ptr, morse_code[36]); // Space
            ptr += strlen(morse_code[36]);
        }
        *ptr++ = ' '; // Add space between Morse codes
        input++;
    }
    *ptr = '\0'; // Null terminate the string
}

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH * 5]; // Allocate more space to hold Morse code

    printf("Welcome to the Morse Code Converter!\n");
    printf("Enter text (up to %d characters): ", MAX_LENGTH - 1);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character if present
        input[strcspn(input, "\n")] = '\0'; 
        
        to_morse(input, output);
        
        printf("Original Text: %s\n", input);
        printf("Morse Code: %s\n", output);
    } else {
        printf("Error reading input. Please try again.\n");
    }

    return 0;
}