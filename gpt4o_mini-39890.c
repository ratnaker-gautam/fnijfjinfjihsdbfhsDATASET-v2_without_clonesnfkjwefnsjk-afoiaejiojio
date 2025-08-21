//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Morse code definitions for each letter and number
#define ALPHABET_SIZE 26
#define NUMBERS_SIZE 10

const char *morse_code[] = {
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
};

// Morse code for digits
const char *morse_digits[] = {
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

// Function to convert a character to Morse code
const char *char_to_morse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morse_code[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morse_digits[c - '0'];
    } else {
        return ""; // Return empty string for unsupported characters
    }
}

// Function to clean and prepare the input string
void clean_input(char *input) {
    int j = 0;
    for (int i = 0; input[i]; i++) {
        char c = input[i];
        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
            input[j++] = c;
        } else if (c == ' ') {
            if (j > 0 && input[j - 1] != ' ') {
                input[j++] = ' '; // Keep single space for word separation
            }
        }
    }
    input[j] = '\0'; // Null terminate the cleaned string
}

// Function to convert input string to Morse code
void text_to_morse(const char *input) {
    int len = strlen(input);
    
    printf("Morse Code Representation:\n");
    for (int i = 0; i < len; i++) {
        char c = input[i];
        
        if (c == ' ') {
            printf("   "); // Space between words
        } else {
            const char *morse = char_to_morse(c);
            printf("%s ", morse);
        }
    }
    printf("\n");
}

int main() {
    char input[100];
    
    printf("Enter text to convert to Morse code (letters and digits only):\n");
    
    // Read input from user
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Convert to uppercase
        for (int i = 0; input[i]; i++) {
            input[i] = toupper(input[i]);
        }
        
        // Clean and prepare the input
        clean_input(input);
        
        // Convert cleaned input to Morse code
        text_to_morse(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }
    
    return 0;
}