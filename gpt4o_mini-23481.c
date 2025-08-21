//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MORSE_CODE_COUNT 36

// Morse code representation of alphanumeric characters
const char *morse_code[MORSE_CODE_COUNT] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", 
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", 
    "..-", "...-", ".--", "-..-", "-.--", "--..", // A-Z
    "-----", ".----", "..---", "...--", "....-", 
    ".....", "-....", "--...", "---..", "----.", // 0-9
};

// Function to convert a character to Morse code
const char* char_to_morse(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return morse_code[ch - 'A'];
    } else if (ch >= '0' && ch <= '9') {
        return morse_code[ch - '0' + 26]; // Offset for numbers
    }
    return ""; // Return an empty string for non-alphanumeric characters
}

// Function to convert text to Morse code
void text_to_morse(const char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        char ch = toupper(text[i]); // Convert to uppercase
        const char *morse = char_to_morse(ch);
        if (strlen(morse) > 0) {
            printf("%s ", morse); // Print Morse code with space
        } else if (ch == ' ') {
            printf("/ "); // Use '/' for space between words
        }
    }
    printf("\n"); // New line at the end of the output
}

// Main function to execute the program logic
int main() {
    char input[MAX_LENGTH];

    printf("Welcome to Text to Morse Code Converter!\n");
    printf("Enter text (max %d characters): ", MAX_LENGTH - 1);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = 0; // Remove newline character
        printf("Morse Code: ");
        text_to_morse(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
    }

    return 0;
}