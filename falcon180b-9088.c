//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 5
#define MAX_CODE_NUMBER 256

typedef struct {
    char *code;
    int length;
} MorseCode;

MorseCode morse_codes[] = {
    {"A", 1}, {"B", 2}, {"C", 3}, {"D", 4}, {"E", 5}, {"F", 6}, {"G", 7}, 
    {"H", 8}, {"I", 2}, {"J", 3}, {"K", 4}, {"L", 5}, {"M", 6}, {"N", 7}, 
    {"O", 8}, {"P", 5}, {"Q", 6}, {"R", 7}, {"S", 8}, {"T", 2}, {"U", 3}, 
    {"V", 4}, {"W", 5}, {"X", 6}, {"Y", 7}, {"Z", 8}, {"0", 5}, {"1", 6}, 
    {"2", 7}, {"3", 8}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, 
    {"9", 5}, {".", 1}, {"-", 3}, {"?", 8}, {"!", 5}, {"/", 6}, {"\"", 8}, 
    {" ", 7}
};

int get_morse_code_index(char c) {
    for (int i = 0; i < MAX_CODE_NUMBER; i++) {
        if (morse_codes[i].code[0] == c) {
            return i;
        }
    }
    return -1;
}

void convert_to_morse_code(char *input) {
    int i = 0;
    while (input[i]) {
        int code_index = get_morse_code_index(input[i]);
        if (code_index!= -1) {
            for (int j = 0; j < morse_codes[code_index].length; j++) {
                printf(".");
                usleep(100000);
            }
        }
        i++;
    }
    printf("\n");
}

int main() {
    char input[MAX_CODE_LENGTH];
    printf("Enter text to convert to Morse code: ");
    fgets(input, MAX_CODE_LENGTH, stdin);
    convert_to_morse_code(input);
    return 0;
}