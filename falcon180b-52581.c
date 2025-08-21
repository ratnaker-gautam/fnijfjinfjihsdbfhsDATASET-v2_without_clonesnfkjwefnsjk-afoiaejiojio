//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MORSE_CODE_TABLE_SIZE 26

typedef struct {
    char letter;
    char morse_code[5];
} MorseCodeTable;

MorseCodeTable morse_code_table[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."}, {'F', "..-."}, {'G', "--."},
    {'H', "...."}, {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."},
    {'O', "---"}, {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"}, {'U', "..-"},
    {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"}, {'Z', "--.."}, {'1', ".----"}, {'2', "..---"},
    {'3', "...--"}, {'4', "....-"}, {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
    {'0', "-----"}
};

int main(void) {
    char input_text[1000];
    int input_text_length;
    char morse_code_output[1000];
    int morse_code_output_length;

    printf("Enter text to convert to Morse code: ");
    fgets(input_text, sizeof(input_text), stdin);
    input_text_length = strlen(input_text);

    morse_code_output_length = 0;
    for (int i = 0; i < input_text_length; i++) {
        if (isalpha(input_text[i])) {
            int morse_code_index = tolower(input_text[i]) - 'a';

            if (morse_code_index >= 0 && morse_code_index < MORSE_CODE_TABLE_SIZE) {
                strcat(morse_code_output, morse_code_table[morse_code_index].morse_code);
                morse_code_output_length += strlen(morse_code_table[morse_code_index].morse_code);
            } else {
                printf("Invalid character: %c\n", input_text[i]);
            }
        } else if (isspace(input_text[i])) {
            strcat(morse_code_output, "/");
            morse_code_output_length++;
        }
    }

    printf("Morse code output: %s\n", morse_code_output);

    return 0;
}