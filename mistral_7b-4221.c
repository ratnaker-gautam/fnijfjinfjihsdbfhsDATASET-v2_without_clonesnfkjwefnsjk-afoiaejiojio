//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ZORGON_ALPHABET_SIZE 10

char zorgon_alphabet[ZORGON_ALPHABET_SIZE] = {'Z', 'R', 'G', 'O', 'N', 'Q', 'W', 'E', 'C', 'I'};
char english_alphabet[26] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};

int eng_to_zorgon(char c) {
    int i;
    for (i = 0; i < 26; i++) {
        if (english_alphabet[i] == c) return i;
    }
    return -1;
}

void zorgon_to_eng(int zorgon, char *eng) {
    int i;
    for (i = 0; i < ZORGON_ALPHABET_SIZE; i++) {
        if (i == zorgon % ZORGON_ALPHABET_SIZE) {
            *eng++ = zorgon_alphabet[i];
            zorgon /= ZORGON_ALPHABET_SIZE;
        } else {
            *eng++ = ' ';
        }
    }
    *eng = '\0';
}

void translate(char *english, char *zorgon) {
    int i, j, eng_len, zorgon_len;
    for (i = 0, eng_len = 0; english[eng_len++] != '\0'; i++) {
        int eng_char = eng_to_zorgon(english[i]);
        if (eng_char == -1) {
            printf("Error: Unknown English character '%c' in input.\n", english[i]);
            return;
        }
        zorgon_to_eng(eng_char, zorgon + i * 3);
    }
    zorgon[eng_len * 3] = '\0';
}

int main(void) {
    char english[100], zorgon[300];

    printf("Enter English text: ");
    fgets(english, sizeof(english), stdin);
    english[strcspn(english, "\n")] = '\0';

    translate(english, zorgon);

    printf("Zorgon translation:\n%s\n", zorgon);

    return 0;
}