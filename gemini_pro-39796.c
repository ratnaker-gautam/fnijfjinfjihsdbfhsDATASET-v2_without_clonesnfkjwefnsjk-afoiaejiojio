//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_MORSE_CODE_LENGTH 4096

// Morse code table
static const char *morse_code_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-",
    "...-", ".-..", "-..-", "-.--", "--..", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----.", "-----", "|", ",", "?", "/", "(", ")", "&"};

// Function to convert a character to Morse code
static void char_to_morse_code(char c, char *morse_code) {
    int index = c - 'A';
    if (index >= 0 && index < 26) {
        strcpy(morse_code, morse_code_table[index]);
    } else {
        strcpy(morse_code, "");
    }
}

// Function to convert a string to Morse code
static void string_to_morse_code(char *input, char *morse_code) {
    int input_length = strlen(input);
    int morse_code_length = 0;
    for (int i = 0; i < input_length; i++) {
        char c = input[i];
        if (c >= 'A' && c <= 'Z') {
            char temp[6];
            char_to_morse_code(c, temp);
            strcat(morse_code, temp);
            strcat(morse_code, " ");
            morse_code_length += strlen(temp) + 1;
        } else if (c >= 'a' && c <= 'z') {
            char temp[6];
            char_to_morse_code(c - 32, temp);
            strcat(morse_code, temp);
            strcat(morse_code, " ");
            morse_code_length += strlen(temp) + 1;
        } else if (c == ' ') {
            strcat(morse_code, " ");
            morse_code_length++;
        }
    }
    morse_code[morse_code_length] = '\0';
}

// Function to print the Morse code
static void print_morse_code(char *morse_code) {
    printf("Morse code: %s\n", morse_code);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char morse_code[MAX_MORSE_CODE_LENGTH];

    printf("Enter a string to convert to Morse code: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    string_to_morse_code(input, morse_code);
    print_morse_code(morse_code);

    return 0;
}