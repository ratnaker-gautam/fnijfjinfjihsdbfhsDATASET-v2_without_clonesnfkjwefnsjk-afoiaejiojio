//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: Cyberpunk
// Cyberpunk Text to Morse Code Conversion Program
#include <stdio.h>
#include <string.h>

// Define Morse Code characters
const char* MORSE_CODE[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."
};

// Define a function to convert a character to Morse Code
char* char_to_morse(char c) {
    for (int i = 0; i < sizeof(MORSE_CODE) / sizeof(MORSE_CODE[0]); i++) {
        if (c == MORSE_CODE[i][0]) {
            return MORSE_CODE[i];
        }
    }
    return NULL;
}

// Define a function to convert a string to Morse Code
char* string_to_morse(char* s) {
    char* morse = "";
    for (int i = 0; i < strlen(s); i++) {
        char* c = char_to_morse(s[i]);
        if (c != NULL) {
            strcat(morse, c);
        }
    }
    return morse;
}

// Define a function to convert a string to Morse Code with spaces
char* string_to_morse_with_spaces(char* s) {
    char* morse = "";
    for (int i = 0; i < strlen(s); i++) {
        char* c = char_to_morse(s[i]);
        if (c != NULL) {
            strcat(morse, c);
            strcat(morse, " ");
        }
    }
    return morse;
}

// Test the functions
int main() {
    char* test1 = "Hello World";
    char* test2 = "The quick brown fox jumps over the lazy dog";
    char* test3 = "The quick brown fox jumps over the lazy dog.";

    printf("Test 1: %s\n", string_to_morse(test1));
    printf("Test 2: %s\n", string_to_morse(test2));
    printf("Test 3: %s\n", string_to_morse_with_spaces(test3));

    return 0;
}