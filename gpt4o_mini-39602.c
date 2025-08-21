//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length for the input text and Morse code
#define MAX_TEXT_LENGTH 1000
#define MAX_MORSE_LENGTH 6000

// Morse code representation for each character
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

// Function to get Morse code for a given character
const char *get_morse_code(char ch) {
    if (isalpha(ch)) {
        return morse_code[toupper(ch) - 'A'];
    } else if (isdigit(ch)) {
        return morse_code[ch - '0' + 26];
    } else if (ch == ' ') {
        return "/"; // Using '/' to denote a space in Morse code
    } else {
        return ""; // In case of unsupported character
    }
}

// Function to convert text to Morse code
void text_to_morse(const char *text, char *morse_result) {
    int length = strlen(text);
    morse_result[0] = '\0'; // Initialize the result string

    for (int i = 0; i < length; i++) {
        const char *code = get_morse_code(text[i]);
        if (strlen(code) > 0) {
            strcat(morse_result, code);
            strcat(morse_result, " "); // Add space between Morse codes
        }
    }
}

// Main function
int main() {
    char input_text[MAX_TEXT_LENGTH];
    char morse_output[MAX_MORSE_LENGTH];

    printf("Welcome to the Text to Morse Code Converter!\n");
    printf("Please enter the text you want to convert (max %d characters):\n", MAX_TEXT_LENGTH);
    
    // Take input from the user
    fgets(input_text, sizeof(input_text), stdin);
    // Remove trailing newline if there is one
    input_text[strcspn(input_text, "\n")] = 0;

    // Convert the input text to Morse code
    text_to_morse(input_text, morse_output);

    // Display the result
    printf("Morse Code: %s\n", morse_output);

    return 0;
}