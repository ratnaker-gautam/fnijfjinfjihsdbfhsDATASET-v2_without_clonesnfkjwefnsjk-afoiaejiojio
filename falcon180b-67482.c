//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1000

typedef struct {
    char letter;
    char morse[6];
} morse_code;

morse_code morse_table[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."}, {'F', "..-."}, {'G', "--."}, {'H', "...."},
    {'I', ".."}, {'J', ".---"}, {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"}, {'P', ".--."},
    {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"}, {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"},
    {'Y', "-.--"}, {'Z', "--.."}, {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
    {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."}, {'.', ".-.-.-"}, {',', "--..--"},
    {'?', "..--.."}, {'!', "-.-.--"}, {'/', "-..-."}, {'(', "....-"}, {')', "....."}, {'&', ".-..."}, {':', "---..."},
    {';', "-.-.-."}, {'=', "-...-"}, {'+', ".-.-."}, {'_', "..--.-"}, {'"', ".-..-."}, {'$', "...-..-"}, {'@', ".--.-."}
};

int main() {
    char input[MAX_INPUT_SIZE];
    char *p;
    int i, j;

    printf("Enter the text to be converted to Morse code: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    for (p = input; *p!= '\0'; p++) {
        if (isalpha(*p)) {
            i = toupper(*p) - 'A';
            if (i >= 0 && i <= 25) {
                printf("%c ", morse_table[i].letter);
                for (j = 0; morse_table[i].morse[j]!= '\0'; j++) {
                    printf("%c", morse_table[i].morse[j]);
                }
            } else if (isdigit(*p)) {
                printf("%c ", *p);
            } else {
                printf("%c ", '?');
            }
        } else {
            printf("%c ", *p);
        }
    }

    return 0;
}