//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Morse code alphabet
char *morse_code[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", "..--", "-....", "--...",
    "---..", ".-.-.-", "--..--", ".----.", "..---", "...--", "....-",
    ".....", "-....-", "--...", "---..", "----.", "-----"
};

// Define the inverse Morse code alphabet
char *inv_morse_code[] = {
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J",
    "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T",
    "U", "V", "W", "X", "Y", "Z", "1", "2", "3", "4",
    "5", "6", "7", "8", "9", "0", " "
};

// Convert a text string to Morse code
char *text_to_morse(char *text) {
    int len = strlen(text);
    char *morse_code_text = malloc(len * 5); // Allocate enough space for the Morse code text
    int i, j;
    for (i = 0; i < len; i++) {
        char letter = text[i];
        for (j = 0; j < 26; j++) {
            if (letter == inv_morse_code[j][0]) {
                strcat(morse_code_text, morse_code[j]);
                break;
            }
        }
        if (letter == ' ') {
            strcat(morse_code_text, " ");
        }
    }
    return morse_code_text;
}

// Convert a Morse code string to text
char *morse_to_text(char *morse_code) {
    int len = strlen(morse_code);
    char *text = malloc(len / 5); // Allocate enough space for the text
    int i, j;
    int start = 0;
    int end = 0;
    for (i = 0; i < len; i++) {
        if (morse_code[i] == ' ') {
            end = i;
            char *substring = strndup(morse_code + start, end - start);
            for (j = 0; j < 36; j++) {
                if (strcmp(substring, morse_code[j]) == 0) {
                    strncat(text, inv_morse_code[j], 1);
                    break;
                }
            }
            start = i + 1;
            end = i + 1;
        }
    }
    return text;
}

// Main function
int main() {
    char *text = "Hello World";
    char *morse_code_text = text_to_morse(text);
    printf("Morse code text: %s\n", morse_code_text);
    char *text_from_morse = morse_to_text(morse_code_text);
    printf("Text from Morse code: %s\n", text_from_morse);
    return 0;
}