//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: lively
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_CODE_LENGTH 7
#define MAX_CODE_WORD_LENGTH 5
#define MORSE_TABLE_LENGTH 26

typedef struct {
    char letter;
    char *morse_code;
} MorseCodeTable;

MorseCodeTable morse_table[MORSE_TABLE_LENGTH] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."}, {'F', "..-."}, {'G', "--."},
    {'H', "...."}, {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."},
    {'O', "---"}, {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"}, {'U', "..-"},
    {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"}, {'Z', "--.."}, {'1', ".----"}, {'2', "..---"},
    {'3', "...--"}, {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
    {'0', "-----"}
};

int main() {
    char input_text[1000];
    char output_morse_code[1000];
    int input_text_length;
    int output_morse_code_length;
    int i;
    int j;
    int k;
    int word_length;

    printf("Enter the text to convert to Morse code: ");
    fgets(input_text, 1000, stdin);

    input_text_length = strlen(input_text);
    output_morse_code_length = 0;

    for (i = 0; i < input_text_length; i++) {
        if (isalpha(input_text[i])) {
            for (j = 0; j < MORSE_TABLE_LENGTH; j++) {
                if (morse_table[j].letter == toupper(input_text[i])) {
                    strcat(output_morse_code, morse_table[j].morse_code);
                    output_morse_code_length += strlen(morse_table[j].morse_code);
                    break;
                }
            }
        } else if (isspace(input_text[i])) {
            strcat(output_morse_code, "/");
            output_morse_code_length++;
        }
    }

    printf("Morse code: %s\n", output_morse_code);

    return 0;
}