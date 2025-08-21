//GPT-4o-mini DATASET v1.0 Category: Text to Morse code conversion ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define DOT '.'
#define DASH '-'
#define SPACE ' '

typedef struct {
    char character;
    const char *morse;
} MorseCode;

// Morse code mapping for A-Z and 0-9
MorseCode morse_table[] = {
    {'A', ".-"},    {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, 
    {'E', "."},     {'F', "..-."}, {'G', "--."},  {'H', "...."},
    {'I', ".."},    {'J', ".---"}, {'K', "-.-"},  {'L', ".-.."},
    {'M', "--"},    {'N', "-."},   {'O', "---"},  {'P', ".--."},
    {'Q', "--.-"},  {'R', ".-."},  {'S', "..."},  {'T', "-"},
    {'U', "..-"},   {'V', "...-"}, {'W', ".--"},  {'X', "-..-"},
    {'Y', "-.--"},  {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."},
    {'8', "---.."}, {'9', "----."},
    {' ', " "}
};

#define TABLE_SIZE (sizeof(morse_table) / sizeof(morse_table[0]))

const char* char_to_morse(char c) {
    c = toupper(c);  // Convert to uppercase
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (morse_table[i].character == c) {
            return morse_table[i].morse;
        }
    }
    return NULL; // Character not found in table
}

void text_to_morse(const char *input, char *output) {
    char *ptr = output;
    for (int i = 0; input[i] != '\0'; i++) {
        const char *morse = char_to_morse(input[i]);
        if (morse) {
            // Append Morse code and a space
            strcpy(ptr, morse);
            ptr += strlen(morse);
            *ptr = SPACE; // Space after each Morse code
            ptr++;
        }
    }
    // Remove last space
    if (ptr != output) {
        *(--ptr) = '\0';
    } else {
        *ptr = '\0'; // Edge case for empty input
    }
}

void display_morse(const char *morse_code) {
    printf("Morse Code:\n%s\n", morse_code);
}

int main() {
    char input[MAX_INPUT];
    char morse_output[MAX_INPUT * 5]; // Worst case scenario, long input

    printf("Enter text to convert to Morse code: ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        text_to_morse(input, morse_output);
        display_morse(morse_output);
    } else {
        perror("Error reading input");
        exit(EXIT_FAILURE);
    }

    return 0;
}