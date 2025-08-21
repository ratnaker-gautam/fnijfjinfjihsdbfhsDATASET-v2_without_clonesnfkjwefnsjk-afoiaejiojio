//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: satisfied
#include <stdio.h>
#include <string.h>

char morse_code[3][4] = {
    {'.---', '-..---', '.-..---', '-.--.'},
    {'.---', '-..---', '.-..---', '-.--.'},
    {'..---', '-..---', '.-..---', '-.--.'}
};

void translate_text_to_morse(char text[]) {
    int i = 0;
    char word[20];
    word[0] = '\0';

    for (i = 0; text[i] != '\0'; i++) {
        switch (text[i]) {
            case 'a':
            case 'A':
                strcat(word, morse_code[0][0]);
                break;
            case 'b':
            case 'B':
                strcat(word, morse_code[0][1]);
                break;
            case 'c':
            case 'C':
                strcat(word, morse_code[0][2]);
                break;
            case 'd':
            case 'D':
                strcat(word, morse_code[0][3]);
                break;
            case 'e':
            case 'E':
                strcat(word, morse_code[1][0]);
                break;
            case 'f':
            case 'F':
                strcat(word, morse_code[1][1]);
                break;
            case 'g':
            case 'G':
                strcat(word, morse_code[1][2]);
                break;
            case 'h':
            case 'H':
                strcat(word, morse_code[1][3]);
                break;
            case 'i':
            case 'I':
                strcat(word, morse_code[2][0]);
                break;
            case 'j':
            case 'J':
                strcat(word, morse_code[2][1]);
                break;
            case 'k':
            case 'K':
                strcat(word, morse_code[2][2]);
                break;
            case 'l':
            case 'L':
                strcat(word, morse_code[2][3]);
                break;
            case 'm':
            case 'M':
                strcat(word, "---");
                break;
            case 'n':
            case 'N':
                strcat(word, "-.");
                break;
            case 'o':
            case 'O':
                strcat(word, "---");
                break;
            case 'p':
            case 'P':
                strcat(word, ".---");
                break;
            case 'q':
            case 'Q':
                strcat(word, "--.");
                break;
            case 'r':
            case 'R':
                strcat(word, ".-.");
                break;
            case 's':
            case 'S':
                strcat(word, "...");
                break;
            case 't':
            case 'T':
                strcat(word, "-");
                break;
            case 'u':
            case 'U':
                strcat(word, "..-");
                break;
            case 'v':
            case 'V':
                strcat(word, "...-");
                break;
            case 'w':
            case 'W':
                strcat(word, ".---");
                break;
            case 'x':
            case 'X':
                strcat(word, "-..");
                break;
            case 'y':
            case 'Y':
                strcat(word, "--.");
                break;
            case 'z':
            case 'Z':
                strcat(word, ".-..");
                break;
            case ' ':
                strcat(word, "/");
                break;
            default:
                break;
        }
        strcat(word, " ");

        if (word[0] != '\0') {
            printf("%s ", word);
            word[0] = '\0';
        }
    }

    printf("\n");
}

int main() {
    translate_text_to_morse("HELLO WORLD!");

    return 0;
}