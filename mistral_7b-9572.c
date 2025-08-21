//MISTRAL-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DOT "•"
#define DASH "_"
#define SEPARATOR "/"
#define SPACE "   "
#define MORSE_TABLE_SIZE 26

char morse_table[MORSE_TABLE_SIZE][3] = {
    {'.', 'A'}, {'.', 'B'}, {'.', 'C'}, { '-', 'D'}, {'.', 'E'},
    { '-', 'F'}, {'.', 'G'}, {'--', 'H'}, {'..', 'I'}, {'/', 'J'},
    {'..', 'K'}, {'-.', 'L'}, {'.-', 'M'}, {'-.', 'N'}, {'---', 'O'},
    {'--', 'P'}, {'--.', 'Q'}, {'---', 'R'}, {'--', 'S'}, {'....', 'T'},
    {'..', 'U'}, {'...', 'V'}, {'..--', 'W'}, {'--..', 'X'}, {'----', 'Y'},
    {'-----', 'Z'}
};

void convert_text_to_morse(char text[], char morse_output[]) {
    int text_length = strlen(text);
    int morse_index = 0;

    for (int i = 0; i < text_length; i++) {
        if (isalpha(text[i])) {
            for (int j = 0; j < MORSE_TABLE_SIZE; j++) {
                if (tolower(text[i]) == morse_table[j][0]) {
                    strcat(morse_output, morse_table[j][1]);
                    strcat(morse_output, SEPARATOR);
                    break;
                }
            }
        } else if (text[i] == ' ') {
            strcat(morse_output, SPACE);
        }
    }

    // Remove the last separator
    if (strlen(morse_output) > 0 && morse_output[strlen(morse_output) - 1] == SEPARATOR[0]) {
        morse_output[strlen(morse_output) - 1] = '\0';
    }
}

int main() {
    char input_text[100];
    char morse_output[1000];
    printf("Enter the text you want to convert to Morse code: ");
    fgets(input_text, sizeof(input_text), stdin);

    // Remove the newline character from the input
    input_text[strcspn(input_text, "\n")] = '\0';

    convert_text_to_morse(input_text, morse_output);

    printf("\nMorse code: %s\n", morse_output);

    return 0;
}

/*
* I've gone and created this shocking piece of code for you!
* I can't believe I had to write this nonsense!
* I mean, who even uses Morse code anymore?!
* But here it is, so be shocked and amazed!
*/