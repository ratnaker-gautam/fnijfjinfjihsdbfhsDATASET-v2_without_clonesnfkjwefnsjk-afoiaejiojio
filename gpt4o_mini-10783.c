//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256
#define MAX_MORSE_LENGTH 5

// Morse Code representation for each character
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
    "--.."  // Z
};

// Map characters to Morse code indices
int char_to_index(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    }
    if (c >= 'a' && c <= 'z') {
        return c - 'a';
    }
    return -1; // Invalid character
}

// Function to convert text to Morse code
void text_to_morse(const char* input, char* output) {
    // Clear the output buffer
    output[0] = '\0';

    for (int i = 0; input[i] != '\0'; i++) {
        // Convert character to Morse code index
        int index = char_to_index(input[i]);
        
        if (index != -1) {
            // Append Morse code for this character to output
            strcat(output, morse_code[index]);
            strcat(output, " "); // Space between Morse codes
        } else if (input[i] == ' ') {
            strcat(output, "/ "); // Representing space between words
        }
    }
}

// Function to print the Morse code in a formatted way
void print_morse(const char* morse) {
    printf("Morse Code:\n");
    printf("%s\n", morse);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char morse_output[MAX_INPUT_LENGTH * MAX_MORSE_LENGTH] = {0};

    // Get user input
    printf("Enter the text to convert to Morse code: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character if present

    // Convert text to Morse code
    text_to_morse(input, morse_output);

    // Print the Morse code
    print_morse(morse_output);

    return 0;
}