//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: configurable
#include <stdio.h>
#include <string.h>

#define MAX_Morse_CODE_LENGTH 30

char morse_code[MAX_Morse_CODE_LENGTH][3] = {
    {'.---', '-..---', '.-..---'},
    {'-..', '--.---', '-..---'},
    {'.---.', '-....', '.-..---'},
    {'.---', '-..---', '.-.--'},
    {'.---', '-..---', '.---.'}
};

void convert_text_to_morse_code(char text[]) {
    int text_length = strlen(text);
    for (int i = 0; i < text_length; i++) {
        char character = text[i];
        switch (character) {
            case 'a':
            case 'A':
                printf("%s ", morse_code[0][0]);
                break;
            case 'b':
            case 'B':
                printf("%s ", morse_code[0][1]);
                break;
            case 'c':
            case 'C':
                printf("%s ", morse_code[0][2]);
                break;
            case 'd':
            case 'D':
                printf("%s ", morse_code[1][0]);
                break;
            case 'e':
            case 'E':
                printf("%s ", morse_code[1][1]);
                break;
            default:
                printf("Unknown character: %c", character);
                break;
        }
    }
    printf("\n");
}

int main() {
    char text[] = "Hello, world!";
    convert_text_to_morse_code(text);

    return 0;
}