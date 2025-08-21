//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code table
char *morse_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", ".----", "..---", "...--",
    "....-", ".....", "-....", "--...", "---..", "----.", "-----", "|"
};

// Character to Morse code conversion table
char char_to_morse[256];

// Initializes the character to Morse code conversion table
void init_char_to_morse() {
    for (int i = 0; i < 256; i++) {
        char_to_morse[i] = 0;
    }
    for (int i = 0; i < 26; i++) {
        char_to_morse['A' + i] = 'A' + i;
        char_to_morse['a' + i] = 'a' + i;
    }
    for (int i = 0; i < 10; i++) {
        char_to_morse['0' + i] = '0' + i;
    }
    char_to_morse[' '] = ' ';
    char_to_morse['.'] = '.';
    char_to_morse[','] = ',';
    char_to_morse['?'] = '?';
    char_to_morse['!'] = '!';
}

// Converts a character to Morse code
char *char_to_morse_code(char c) {
    if (c < 0 || c >= 256) {
        return NULL;
    }
    return morse_table[char_to_morse[c] - 'A'];
}

// Converts a string to Morse code
char *str_to_morse_code(char *str) {
    int len = strlen(str);
    char *morse_code = malloc(len * 5 + 1);
    int idx = 0;
    for (int i = 0; i < len; i++) {
        char *c_morse_code = char_to_morse_code(str[i]);
        if (c_morse_code == NULL) {
            continue;
        }
        strcpy(morse_code + idx, c_morse_code);
        idx += strlen(c_morse_code);
        morse_code[idx++] = ' ';
    }
    morse_code[idx] = '\0';
    return morse_code;
}

// Prints the Morse code representation of a string
void print_morse_code(char *morse_code) {
    printf("%s\n", morse_code);
}

int main() {
    // Initialize the character to Morse code conversion table
    init_char_to_morse();

    // Get the input string
    char str[1024];
    printf("Enter a string to convert to Morse code: ");
    scanf("%s", str);

    // Convert the string to Morse code
    char *morse_code = str_to_morse_code(str);

    // Print the Morse code representation of the string
    print_morse_code(morse_code);

    // Free the allocated memory
    free(morse_code);

    return 0;
}