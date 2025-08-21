//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 100

// Morse code representation for letters and digits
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

// Convert a character to Morse code
const char* char_to_morse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morse_code[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morse_code[c - '0' + 26]; // Adjust index for digits
    } else if (c == ' ') {
        return " "; // Space handling
    } else {
        return NULL; // Unsupported character
    }
}

// Main function to handle input and output of Morse code
int main() {
    char input[MAX_INPUT];
    
    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter a string (max %d characters): ", MAX_INPUT - 1);
    
    // Read user input
    fgets(input, MAX_INPUT, stdin);
    
    // Remove trailing newline character (if any)
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    printf("Your Input: %s\n", input);
    printf("Morse Code: ");
    
    // Convert and print Morse code for each character in input
    for (size_t i = 0; i < strlen(input); i++) {
        char current_char = toupper(input[i]); // Convert to uppercase for uniformity
        const char *morse = char_to_morse(current_char);
        
        if (morse != NULL) {
            printf("%s ", morse);
        } else {
            printf(" / "); // Indicate unsupported character
        }
    }
    
    printf("\n"); // New line after output
    return 0;
}