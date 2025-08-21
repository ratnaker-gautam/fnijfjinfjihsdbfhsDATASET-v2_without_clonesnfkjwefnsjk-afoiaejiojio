//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char letter;
    char *morse;
} morse_code;

morse_code morse_codes[] = {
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
    {' ', "  "},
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
};

char *find_morse_code(char letter) {
    for (int i = 0; i < sizeof(morse_codes) / sizeof(morse_code); i++) {
        if (morse_codes[i].letter == letter) {
            return morse_codes[i].morse;
        }
    }
    return NULL;
}

int main() {
    char text[] = "Hello World!";
    char morse_code[strlen(text) * 5];
    int index = 0;

    for (int i = 0; i < strlen(text); i++) {
        char *morse = find_morse_code(text[i]);
        if (morse != NULL) {
            strcpy(&morse_code[index], morse);
            index += strlen(morse);
            morse_code[index++] = ' ';
        }
    }

    printf("Text: %s\n", text);
    printf("Morse Code: %s\n", morse_code);

    return 0;
}