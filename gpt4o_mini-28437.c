//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Morse code mapping for alphabet
char *morse_code[] = {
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

// Function to convert text to Morse Code
void text_to_morse(char *text) {
    int i;
    printf("Morse Code Conversion:\n");
    for (i = 0; i < strlen(text); i++) {
        char ch = toupper(text[i]);
        if (ch >= 'A' && ch <= 'Z') {
            printf("%s ", morse_code[ch - 'A']);
        } else if (ch == ' ') {
            printf(" / "); // Space in Morse Code
        } else {
            printf("? "); // Unknown character
        }
    }
    printf("\n");
}

// Function to get user input
void get_input(char *buffer, size_t size) {
    printf("Enter text to convert to Morse Code (up to %zu characters): ", size - 1);
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
    }
}

// Main Function
int main() {
    // Behold! The magical realms of C programming
    char input_text[256]; // Array to hold user input
    printf("Welcome to the Enchanted Morse Code Converter!\n");
    
    // Get user input
    get_input(input_text, sizeof(input_text));
    
    // Transforming the text
    text_to_morse(input_text);
    
    // Invitation to explore further
    printf("Thank you for using our Morse Code Converter!\n");
    printf("Feel free to try again or even send a message to a friend!\n");
    return 0;
}