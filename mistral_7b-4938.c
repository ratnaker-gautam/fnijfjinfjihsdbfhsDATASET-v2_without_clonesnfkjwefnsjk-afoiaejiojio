//MISTRAL-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_LEN 256
#define MORSE_LEN 64

// Morse code table
const char morse[][MORSE_LEN] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..",
    ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.",
    "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."
};

// Input validation function
bool is_valid_input(const char *input) {
    int len = strlen(input);

    if (len > MAX_LEN) {
        return false;
    }

    for (int i = 0; i < len; i++) {
        if (input[i] < 'A' || input[i] > 'Z' || input[i] > 'Z') {
            return false;
        }
    }

    return true;
}

// Text to Morse code conversion function
void text_to_morse(const char *text, char *morse_output) {
    int text_len = strlen(text);
    int morse_index = 0;

    for (int i = 0; i < text_len; i++) {
        int letter_index = (int)toupper(text[i]) - 'A';

        if (letter_index >= 0 && letter_index < 26) {
            strcpy(morse_output + morse_index, morse[letter_index]);
            morse_index += strlen(morse[letter_index]);

            if (text[i] == ' ') {
                strcpy(morse_output + morse_index, "/");
                morse_index += 1;
            }
        } else {
            morse_output[morse_index++] = text[i];
        }
    }

    morse_output[morse_index] = '\0';
}

int main(void) {
    char text_input[MAX_LEN];
    char morse_output[MORSE_LEN * 2];

    printf("Enter text: ");
    fgets(text_input, sizeof(text_input), stdin);

    // Input validation
    if (!is_valid_input(text_input)) {
        printf("Invalid input!\n");
        return 1;
    }

    // Text to Morse code conversion
    text_to_morse(text_input, morse_output);

    printf("Morse code: %s\n", morse_output);

    return 0;
}