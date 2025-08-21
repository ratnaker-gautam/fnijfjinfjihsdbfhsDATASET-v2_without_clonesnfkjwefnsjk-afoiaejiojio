//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: detailed
#include <stdio.h>
#include <string.h>

char morse_code[4][4] = {
    {'.---', '-..---', '.-..', '--..'},
    {'.---.', '-...', '.-.', '--.'},
    {'.---..', '-..', '.-', '--'},
    {'.---.','-..---','.-..', '--..'}
};

void convert_text_to_morse_code(char text[]) {
    int i = 0;
    char word[20];
    char* ptr = text;
    char* p = word;

    while (*ptr) {
        if (*ptr == ' ') {
            *p = '\0';
            convert_word_to_morse_code(word);
            strcpy(word, "");
            p = word;
        } else {
            *p++ = *ptr;
        }
        ptr++;
    }

    *p = '\0';
    convert_word_to_morse_code(word);
}

void convert_word_to_morse_code(char word[]) {
    int i = 0;
    char* ptr = word;

    for (i = 0; ptr[i] != '\0'; i++) {
        switch (ptr[i]) {
            case 'a':
                printf("%s ", morse_code[0][0]);
                break;
            case 'b':
                printf("%s ", morse_code[0][1]);
                break;
            case 'c':
                printf("%s ", morse_code[0][2]);
                break;
            case 'd':
                printf("%s ", morse_code[0][3]);
                break;
            case 'e':
                printf("%s ", morse_code[1][0]);
                break;
            case 'f':
                printf("%s ", morse_code[1][1]);
                break;
            case 'g':
                printf("%s ", morse_code[1][2]);
                break;
            case 'h':
                printf("%s ", morse_code[1][3]);
                break;
            case 'i':
                printf("%s ", morse_code[2][0]);
                break;
            case 'j':
                printf("%s ", morse_code[2][1]);
                break;
            case 'k':
                printf("%s ", morse_code[2][2]);
                break;
            case 'l':
                printf("%s ", morse_code[2][3]);
                break;
            case 'm':
                printf("%s ", morse_code[3][0]);
                break;
            case 'n':
                printf("%s ", morse_code[3][1]);
                break;
            case 'o':
                printf("%s ", morse_code[3][2]);
                break;
            case 'p':
                printf("%s ", morse_code[3][3]);
                break;
            case 'q':
                printf("%s ", morse_code[0][0] + morse_code[0][1] + morse_code[1][0]);
                break;
            case 'r':
                printf("%s ", morse_code[1][0]);
                break;
            case 's':
                printf("%s ", morse_code[1][2]);
                break;
            case 't':
                printf("%s ", morse_code[1][3]);
                break;
            case 'u':
                printf("%s ", morse_code[0][0] + morse_code[1][0]);
                break;
            case 'v':
                printf("%s ", morse_code[0][0] + morse_code[0][1] + morse_code[1][0]);
                break;
            case 'w':
                printf("%s ", morse_code[0][0] + morse_code[1][0]);
                break;
            case 'x':
                printf("%s ", morse_code[0][0] + morse_code[0][1] + morse_code[1][3]);
                break;
            case 'y':
                printf("%s ", morse_code[0][0] + morse_code[0][1] + morse_code[2][0]);
                break;
            case 'z':
                printf("%s ", morse_code[0][0] + morse_code[0][1] + morse_code[2][2]);
                break;
            default:
                printf("Error\n");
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