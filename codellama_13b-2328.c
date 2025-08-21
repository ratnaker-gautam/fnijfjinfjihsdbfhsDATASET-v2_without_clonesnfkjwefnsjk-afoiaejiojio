//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MORSE_CODE_LEN 256

typedef struct {
    char letter;
    char *morse;
} morse_code_t;

morse_code_t morse_codes[] = {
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
    {'1', ".----"},
    {'2', "..---"},
    {'3', "...--"},
    {'4', "....-"},
    {'5', "....."},
    {'6', "-...."},
    {'7', "--..."},
    {'8', "---.."},
    {'9', "----."},
    {'0', "-----"},
    {'.', ".-.-.-"},
    {',', "--..--"},
    {'?', "..--.."},
    {'/', "-..-."},
    {'-', "-....-"},
    {'(', "-.--."},
    {')', "-.--.-"},
    {'"', ".-..-."},
    {':', "---..."},
    {';', "-.-.-."},
    {'@', ".--.-."},
    {'=', "-...-"},
    {'+', ".-.-."},
    {'$', "...-..-"},
    {'&', ".-..."},
    {'!', "-.-.--"},
    {'_', "..--.-"},
    {'"', ".-..-."},
    {'#', ".-.-."},
};

char *morse_to_text(char *morse) {
    char *text = malloc(MORSE_CODE_LEN);
    int i, j, k;

    for (i = 0, j = 0, k = 0; morse[i] != '\0'; i++) {
        if (morse[i] == ' ') {
            text[j++] = ' ';
            continue;
        }
        for (k = 0; morse_codes[k].letter != '\0'; k++) {
            if (strcmp(morse_codes[k].morse, &morse[i]) == 0) {
                text[j++] = morse_codes[k].letter;
                break;
            }
        }
    }
    text[j] = '\0';

    return text;
}

int main() {
    char *morse = ".--. --- ... -.-.-";
    char *text = morse_to_text(morse);

    printf("%s\n", text);

    return 0;
}