//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: decentralized
#include <stdio.h>
#include <string.h>

char morse_code[4][4] = {
    {'.---', '-..---', '.-..', '-..'},
    {'.---', '-..---', '.-..', '--.'},
    {'.---', '-..---', '.-..', '---.'},
    {'.---', '-..---', '.---.', '--..'}
};

void translate_text_to_morse(char text[]) {
    int i = 0;
    char word[20];
    char *p = text;

    while (*p) {
        if (*p == ' ') {
            printf("\n");
            word[i] = '\0';
            translate_word_to_morse(word);
            i = 0;
        } else {
            word[i] = *p;
            i++;
        }
        p++;
    }

    word[i] = '\0';
    translate_word_to_morse(word);
}

void translate_word_to_morse(char word[]) {
    int i = 0;
    char letter[4];

    while (word[i] != '\0') {
        letter[0] = word[i];
        translate_letter_to_morse(letter);
        i++;
    }
}

void translate_letter_to_morse(char letter[]) {
    int i = 0;

    for (i = 0; i < 4; i++) {
        if (letter[0] == morse_code[i][0]) {
            printf("%s ", morse_code[i][1]);
        }
    }

    printf("/");
}

int main() {
    translate_text_to_morse("HELLO WORLD!");

    return 0;
}