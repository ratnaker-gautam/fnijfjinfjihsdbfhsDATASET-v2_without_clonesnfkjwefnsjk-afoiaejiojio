//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code dictionary
typedef struct {
    char character;
    char *morse;
} morse_code_entry;

morse_code_entry morse_code[] = {
    {'A', ".-"},
    {'B', "-..."},
    {'C', "-.-."},
    {'D', "-.."},
    {'E', "."},
    {'F', "..-."},
    {'G', "--."},
    {'H', "...."},
    {'I', ".."},
    {'J', ".---"},
    {'K', "-.-"},
    {'L', ".-.."},
    {'M', "--"},
    {'N', "-."},
    {'O', "---"},
    {'P', ".--."},
    {'Q', "--.-"},
    {'R', ".-."},
    {'S', "..."},
    {'T', "-"},
    {'U', "..-"},
    {'V', "...-"},
    {'W', ".--"},
    {'X', "-..-"},
    {'Y', "-.--"},
    {'Z', "--.."},
    {'0', "-----"},
    {'1', ".----"},
    {'2', "..---"},
    {'3', "...--"},
    {'4', "....-"},
    {'5', "....."},
    {'6', "-...."},
    {'7', "--..."},
    {'8', "---.."},
    {'9', "----."},
    {' ', " "}
};

// Print the Morse code for a given character
void print_morse_code(char character) {
    int i;
    for (i = 0; i < sizeof(morse_code) / sizeof(morse_code_entry); i++) {
        if (morse_code[i].character == character) {
            printf("%s ", morse_code[i].morse);
            return;
        }
    }
    printf("Unknown character: %c\n", character);
}

// Convert a string of text to Morse code
void text_to_morse(char *text) {
    int i;
    for (i = 0; i < strlen(text); i++) {
        print_morse_code(text[i]);
    }
    printf("\n");
}

int main() {
    char *text = "Hello world!";
    printf("Original text: %s\n", text);
    text_to_morse(text);
    return 0;
}