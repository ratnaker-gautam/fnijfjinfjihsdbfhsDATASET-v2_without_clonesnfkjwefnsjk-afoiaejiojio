//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Morse code representation of letters and numbers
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
    "--..",  // Z
    "-----",  // 0
    ".----",  // 1
    "..---",  // 2
    "...--",  // 3
    "....-",  // 4
    ".....",  // 5
    "-....",  // 6
    "--...",  // 7
    "---..",  // 8
    "----.",  // 9
    NULL     // End of array
};

// Function to convert text to Morse code
void text_to_morse(const char *text) {
    printf("Converting text to Morse code... Hold on tight!\n");
    for (int i = 0; text[i] != '\0'; i++) {
        char upper_char = toupper(text[i]); // Convert to uppercase for uniformity
        if (upper_char >= 'A' && upper_char <= 'Z') {
            printf("%s ", morse_code[upper_char - 'A']);
        } else if (upper_char >= '0' && upper_char <= '9') {
            printf("%s ", morse_code[upper_char - '0' + 26]); // 26 is where numbers start
        } else if (upper_char == ' ') {
            printf("/ "); // Use / to indicate space between words
        } else {
            printf("? "); // Unknown character
        }
    }
    printf("\nWow, wasn't that fun? 🚀\n");
}

// Main program execution
int main() {
    char input_text[256]; // Buffer for user input
    printf("🎉 Welcome to the Text-to-Morse Code Converter! 🎉\n");
    printf("Please enter a line of text (max 255 characters): ");

    // Read input from the user
    if (fgets(input_text, sizeof(input_text), stdin) != NULL) {
        // Remove newline character if present
        input_text[strcspn(input_text, "\n")] = '\0';
        
        // Call the conversion function
        text_to_morse(input_text);
    }

    printf("Thanks for using the converter! Goodbye! 👋\n");
    return 0;
}