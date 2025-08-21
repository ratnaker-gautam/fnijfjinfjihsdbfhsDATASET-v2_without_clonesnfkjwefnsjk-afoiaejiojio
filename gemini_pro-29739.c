//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct morse_code {
    char character;
    char *code;
};

struct morse_code morse_codes[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."},
    {'F', "..-."}, {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"},
    {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"},
    {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."}, {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"},
    {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."},
    {'9', "----."}, {' ', "  "}, {'?', "..--.."}, {'!', "-.-.--"}, {'/', "-..-."},
    {'\'', ".----."}, {'(', "-.--."}, {')', "-.--.-"}, {'&', ".-..."}, {':', "---..."},
    {',', "--..--"}, {'=', "-...-"}, {'-', "-....-"}, {'.', ".-.-.-"}, {'\n', "  "},
    {'%', "..-.."}, {'@', ".--.-."}, {'$', "...-..-"}, {'"', ".-..-."}
};

#define NUM_CODES (sizeof(morse_codes) / sizeof(struct morse_code))

char *text_to_morse(char *text) {
    int i, j;
    size_t morse_code_len = 0;
    char *morse_code = NULL;

    for (i = 0; text[i] != '\0'; i++) {
        for (j = 0; j < NUM_CODES; j++) {
            if (text[i] == morse_codes[j].character) {
                morse_code_len += strlen(morse_codes[j].code) + 1;
                break;
            }
        }
    }

    morse_code = malloc(morse_code_len + 1);
    if (morse_code == NULL) {
        return NULL;
    }

    morse_code[0] = '\0';
    for (i = 0; text[i] != '\0'; i++) {
        for (j = 0; j < NUM_CODES; j++) {
            if (text[i] == morse_codes[j].character) {
                strcat(morse_code, morse_codes[j].code);
                strcat(morse_code, " ");
                break;
            }
        }
    }

    morse_code[morse_code_len - 1] = '\0';
    return morse_code;
}

int main() {
    char text[] = "Hello World!";
    char *morse_code;

    morse_code = text_to_morse(text);
    if (morse_code == NULL) {
        return EXIT_FAILURE;
    }

    printf("Text: %s\n", text);
    printf("Morse Code: %s\n", morse_code);

    free(morse_code);
    return EXIT_SUCCESS;
}