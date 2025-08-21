//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: complete
#include <stdio.h>
#include <string.h>

// Morse Code dictionary
char *morse_code[] = {
    ".-",     // A
    "-...",   // B
    "-.-.",   // C
    "-..",    // D
    ".",      // E
    "..-.",   // F
    "--.",    // G
    "....",   // H
    "..",     // I
    ".---",   // J
    "-.-",    // K
    ".-..",   // L
    "--",     // M
    "-.",     // N
    "---",    // O
    ".--.",   // P
    "--.-",   // Q
    ".-.",    // R
    "...",    // S
    "-",      // T
    "..-",    // U
    "...-",   // V
    ".--",    // W
    "-..-",   // X
    "-.--",   // Y
    "--.."    // Z
};

// Maps characters to Morse codes
void to_morse_code(char *input) {
    printf("Morse Code: ");
    for (int i = 0; i < strlen(input); i++) {
        char ch = input[i];
        
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morse_code[ch - 'A']);
        } else if (ch >= 'a' && ch <= 'z') {
            printf("%s ", morse_code[ch - 'a']);
        } else if (ch == ' ') {
            printf("/ "); // Space between words
        } else {
            printf("? "); // Unknown character
        }
    }
    printf("\n");
}

// Utility function to get input from the user
void get_input(char *buffer, size_t size) {
    printf("Enter text to convert to Morse Code: ");
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove newline character
        buffer[strcspn(buffer, "\n")] = 0;
    }
}

// Main function
int main() {
    char input[100];

    // Get user input
    get_input(input, sizeof(input));
    
    // Convert input to Morse code
    to_morse_code(input);
    
    return 0;
}