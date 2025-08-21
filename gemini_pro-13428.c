//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Morse code lookup table
char morse_codes[][6] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.","....", "..", ".---", "-.-", ".-..",
    "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--",
    "--..", "-.-.-", "--...", "-...-", ".----", "..---", "...--", "....-", ".....", "-....", "--...",
     "---..", "----.", "-----", "|.", "|-", "||", "|||", "||||", "|v", "|v|", "|vv", "|vv|"
};

// Reverse lookup table to quickly get the corresponding character or key
char morse_chars[] = "abcdefghijklmnopqrstuvwxyz0123456789\".-/| ";
char morse_keys[][4] = {
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X",
    "Y", "Z", "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "STOP", "START", "-.", "---", ".-", "..-", "---.", "-...",
    "-", "....", "..", ".---"
};

// Function to convert a character to Morse code
char* char_to_morse(char c) {
    // Convert character to uppercase
    c = toupper(c);

    // Find the corresponding Morse code in the lookup table
    int index = strchr(morse_chars, c) - morse_chars;
    if (index < 0 || index >= sizeof(morse_codes) / sizeof(morse_codes[0])) {
        return "ERROR";
    }

    return morse_codes[index];
}

// Function to convert a string to Morse code
char* string_to_morse(char* str) {
    // Allocate memory for the Morse code string
    char* morse_str = malloc(strlen(str) * 6 + 1);
    if (morse_str == NULL) {
        return "ERROR";
    }

    // Convert each character to Morse code
    int i, j, k = 0;
    for (i = 0; str[i] != '\0'; i++) {
        char* morse_code = char_to_morse(str[i]);
        for (j = 0; morse_code[j] != '\0'; j++) {
            morse_str[k++] = morse_code[j];
            morse_str[k++] = ' ';
        }
        morse_str[k++] = ' ';
    }
    morse_str[k] = '\0';

    return morse_str;
}

// Function to convert Morse code to a character
char morse_to_char(char* morse) {
    // Find the corresponding character in the reverse lookup table
    int index = 0;
    while (strcmp(morse_codes[index], morse) != 0 && index < sizeof(morse_codes) / sizeof(morse_codes[0])) {
        index++;
    }
    if (index == sizeof(morse_codes) / sizeof(morse_codes[0])) {
        return 'ERROR';
    }

    return morse_chars[index];
}

// Function to convert Morse code to a string
char* morse_to_string(char* morse) {
    // Allocate memory for the string
    char* str = malloc(strlen(morse) / 4 + 1);
    if (str == NULL) {
        return "ERROR";
    }

    // Convert each Morse code to a character
    int i, j, k = 0;
    for (i = 0; morse[i] != '\0'; i++) {
        if (morse[i] == ' ') {
            continue;
        }

        char morse_char[4];
        morse_char[0] = morse[i++];
        morse_char[1] = morse[i++];
        morse_char[2] = morse[i++];
        morse_char[3] = '\0';

        str[k++] = morse_to_char(morse_char);
    }
    str[k] = '\0';

    return str;
}

// Driver code
int main() {
    // Convert a character to Morse code
    char c = 'A';
    char* morse_code = char_to_morse(c);
    printf("Morse code for '%c': %s\n", c, morse_code);

    // Convert a string to Morse code
    char* str = "Hello World!";
    char* morse_str = string_to_morse(str);
    printf("Morse code for '%s': %s\n", str, morse_str);

    // Convert Morse code to a character
    char morse[] = ".-";
    char ch = morse_to_char(morse);
    printf("Character for '%s': %c\n", morse, ch);

    // Convert Morse code to a string
    char* morse_s = ".- ...- .- .-.. -- / ..- . -- .";
    char* s = morse_to_string(morse_s);
    printf("String for '%s': %s\n", morse_s, s);
}