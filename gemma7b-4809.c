//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: future-proof
#include <stdio.h>
#include <string.h>

char morse_code[25][3] = {
    ".-", "-...", "-.-.", "-..", ".",
    "..", "...", "..-.", "--.",
    "....", ".."
};

void convert_text_to_morse_code(char text[]) {
    int i = 0;
    char word[20] = "";

    while (text[i] != '\0') {
        switch (text[i]) {
            case 'a':
                strcat(word, morse_code[0]);
                break;
            case 'b':
                strcat(word, morse_code[1]);
                break;
            case 'c':
                strcat(word, morse_code[2]);
                break;
            case 'd':
                strcat(word, morse_code[3]);
                break;
            case 'e':
                strcat(word, morse_code[4]);
                break;
            case 'f':
                strcat(word, morse_code[5]);
                break;
            case 'g':
                strcat(word, morse_code[6]);
                break;
            case 'h':
                strcat(word, morse_code[7]);
                break;
            case 'i':
                strcat(word, morse_code[8]);
                break;
            case 'j':
                strcat(word, morse_code[9]);
                break;
            case 'k':
                strcat(word, morse_code[10]);
                break;
            case 'l':
                strcat(word, morse_code[11]);
                break;
            case 'm':
                strcat(word, morse_code[12]);
                break;
            case 'n':
                strcat(word, morse_code[13]);
                break;
            case 'o':
                strcat(word, morse_code[14]);
                break;
            case 'p':
                strcat(word, morse_code[15]);
                break;
            case 'q':
                strcat(word, morse_code[16]);
                break;
            case 'r':
                strcat(word, morse_code[17]);
                break;
            case 's':
                strcat(word, morse_code[18]);
                break;
            case 't':
                strcat(word, morse_code[19]);
                break;
            case 'u':
                strcat(word, morse_code[20]);
                break;
            case 'v':
                strcat(word, morse_code[21]);
                break;
            case 'w':
                strcat(word, morse_code[22]);
                break;
            case 'x':
                strcat(word, morse_code[23]);
                break;
            case 'y':
                strcat(word, morse_code[24]);
                break;
            case 'z':
                strcat(word, morse_code[25]);
                break;
            default:
                break;
        }

        i++;
    }

    printf("%s", word);
}

int main() {
    char text[] = "Hello, world!";

    convert_text_to_morse_code(text);

    return 0;
}