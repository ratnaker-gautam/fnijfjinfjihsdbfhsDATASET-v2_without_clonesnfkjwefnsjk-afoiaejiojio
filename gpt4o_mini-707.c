//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Morse code table
const char *morse_code[] = {
    ".-",   "-...", "-.-.", "-..",  ".",    "..-.",
    "--.",  "....", "..",   ".---", "-.-",  ".-..",
    "--",   "-.",   "---",  ".--.", "--.-", ".-.",
    "...",  "-",    "..-",  "...-", ".--",  "-..-",
    "-.--", "--..",  // A-Z
    "-----", ".----", "..---", "...--", "....-", 
    ".....", "-....", "--...", "---..", "----.", // 0-9
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, // 26 empty slots
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL // Padding for safety
};

// Function to convert a character to Morse code
const char* char_to_morse(char c) {
    if (isalpha(c)) {
        return morse_code[toupper(c) - 'A'];
    } else if (isdigit(c)) {
        return morse_code[26 + (c - '0')];
    } else {
        return " "; // Space for unrecognized characters
    }
}

// Function to convert an entire string to Morse code
void text_to_morse(const char *text, char *output) {
    output[0] = '\0'; // Clear output string
    for (size_t i = 0; i < strlen(text); i++) {
        const char *morse = char_to_morse(text[i]);
        if (morse) {
            strcat(output, morse);
            strcat(output, " "); // Add space between Morse characters
        }
    }
}

// Main program
int main() {
    char input[MAX_INPUT_SIZE];
    char morse_output[MAX_INPUT_SIZE * 5]; // Enough space for long output

    printf("Enter text to convert to Morse code (up to 255 characters):\n");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;
        text_to_morse(input, morse_output);
        printf("Morse Code:\n%s\n", morse_output);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}