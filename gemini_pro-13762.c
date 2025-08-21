//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Morse code table
char morse_table[][8] = {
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
    "--..", // Z
    ".----",// 1
    "..---",// 2
    "...--",// 3
    "....-",// 4
    ".....",// 5
    "-....",// 6
    "--...",// 7
    "---..",// 8
    "----.",// 9
    "-----",// 0
    " ",    // space
};

// Define the reverse Morse code table
char reverse_morse_table[256];

// Initialize the reverse Morse code table
void init_reverse_morse_table() {
    for (int i = 0; i < 256; i++) {
        reverse_morse_table[i] = '\0';
    }

    for (int i = 0; i < sizeof(morse_table) / sizeof(morse_table[0]); i++) {
        reverse_morse_table[(int)morse_table[i][0]] = i + 'A';
    }
}

// Convert a character to Morse code
char *char_to_morse(char c) {
    if (c >= 'A' && c <= 'Z') {
        return morse_table[c - 'A'];
    } else if (c >= 'a' && c <= 'z') {
        return morse_table[c - 'a'];
    } else if (c >= '0' && c <= '9') {
        return morse_table[c - '0' + 26];
    } else if (c == ' ') {
        return morse_table[36];
    } else {
        return NULL;
    }
}

// Convert a string to Morse code
char *string_to_morse(char *str) {
    char *morse_code = malloc(strlen(str) * 5 + 1); // Allocate enough memory for the Morse code representation
    int i = 0;
    int j = 0;

    while (str[i] != '\0') {
        char *morse_char = char_to_morse(str[i]);

        if (morse_char != NULL) {
            strcpy(morse_code + j, morse_char);
            j += strlen(morse_char);
            morse_code[j++] = ' '; // Add a space between each character
        }

        i++;
    }

    morse_code[j] = '\0'; // Null-terminate the Morse code string

    return morse_code;
}

// Convert a Morse code string to a character
char morse_to_char(char *morse_code) {
    int i = 0;

    while (morse_table[i][0] != '\0') {
        if (strcmp(morse_table[i], morse_code) == 0) {
            return i + 'A';
        }

        i++;
    }

    return '\0';
}

// Convert a Morse code string to a string
char *morse_to_string(char *morse_code) {
    char *str = malloc(strlen(morse_code) / 5 + 1); // Allocate enough memory for the string representation
    int i = 0;
    int j = 0;

    while (morse_code[i] != '\0') {
        char morse_char[6];
        int k = 0;

        while (morse_code[i] != ' ' && morse_code[i] != '\0') {
            morse_char[k++] = morse_code[i++];
        }

        morse_char[k] = '\0';

        char c = morse_to_char(morse_char);

        if (c != '\0') {
            str[j++] = c;
        }

        i++;
    }

    str[j] = '\0'; // Null-terminate the string

    return str;
}

// Main function
int main() {
    // Initialize the reverse Morse code table
    init_reverse_morse_table();

    // Get the input text
    char *text = "HELLO WORLD";

    // Convert the text to Morse code
    char *morse_code = string_to_morse(text);

    // Print the Morse code
    printf("Morse code: %s\n", morse_code);

    // Convert the Morse code back to text
    char *text2 = morse_to_string(morse_code);

    // Print the text
    printf("Text: %s\n", text2);

    return 0;
}