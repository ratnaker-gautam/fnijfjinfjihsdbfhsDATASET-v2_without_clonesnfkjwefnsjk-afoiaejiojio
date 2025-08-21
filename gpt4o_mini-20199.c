//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Morse Code mappings for A-Z and 0-9
char *morseCode[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..",
    "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

// Function to convert a single character to Morse code
const char* charToMorse(char ch) {
    if (isalpha(ch)) {
        // Convert uppercase alphabet to its Morse code representation
        return morseCode[toupper(ch) - 'A'];
    } else if (isdigit(ch)) {
        // Convert digits to Morse code
        return morseCode[ch - '0' + 26]; // Digits start at index 26
    } else {
        // Return space for unsupported characters
        return " ";
    }
}

// Function to convert text to Morse code
void textToMorse(const char *text, char *output) {
    output[0] = '\0';  // Initialize output string

    // Loop through each character in the input text
    for (int i = 0; text[i] != '\0'; i++) {
        const char *morse = charToMorse(text[i]);
        strcat(output, morse); // Append Morse code
        strcat(output, " ");    // Add space between letters
    }
}

// Entry point of the program
int main() {
    char input[256];  // Buffer for input text
    char output[512]; // Buffer for Morse code output

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter your text (limited to 255 characters):\n");

    // Read input from user
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if it exists
        input[strcspn(input, "\n")] = 0;
        
        // Convert text to Morse code
        textToMorse(input, output);

        // Output the final Morse code
        printf("\nMorse Code:\n%s\n", output);
    } else {
        fprintf(stderr, "Error reading input!\n");
        return 1;
    }

    return 0;
}