//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code table
char *morse_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", "-.-", "-...", "-.--", "--.-",
    ".-..-", "-.--.-", ".-.-.-", "---...", "...--", ".-.-.", "-....", "--...",
    "....-", ".....", "-....-", "--...", "-..-.", "---..", "-.-.--", "--..--",
    "-.--", "-.--.-", ".-..-.", "...--.-", "-....-", "-.-.--", "--..--", "-.-.-",
    "---..."
};

// Function to convert a character to Morse code
char *char_to_morse(char c) {
    if (c >= 'a' && c <= 'z') {
        return morse_table[c - 'a'];
    } else if (c >= 'A' && c <= 'Z') {
        return morse_table[c - 'A'];
    } else if (c >= '0' && c <= '9') {
        return morse_table[c - '0' + 26];
    } else {
        return NULL;
    }
}

// Function to convert a string to Morse code
char *string_to_morse(char *str) {
    int len = strlen(str);
    char *morse_code = malloc(len * 5);
    if (morse_code == NULL) {
        return NULL;
    }
    int i;
    int j = 0;
    for (i = 0; i < len; i++) {
        char *morse = char_to_morse(str[i]);
        if (morse != NULL) {
            strcpy(morse_code + j, morse);
            j += strlen(morse);
            morse_code[j++] = ' ';
        }
    }
    morse_code[j] = '\0';
    return morse_code;
}

// Function to print the Morse code of a string
void print_morse_code(char *morse_code) {
    printf("%s\n", morse_code);
}

// Main function
int main() {
    char *str = "Hello World!";

    char *morse_code = string_to_morse(str);
    if (morse_code == NULL) {
        fprintf(stderr, "Error: Out of memory.\n");
        return EXIT_FAILURE;
    }

    print_morse_code(morse_code);

    free(morse_code);

    return EXIT_SUCCESS;
}