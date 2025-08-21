//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define ALIEN_ALPHABET_SIZE 25
#define XOR_SHIFT_ROUNDS 7

char alien_alphabet[ALIEN_ALPHABET_SIZE] = {'&', '*', '+', '-', '=', '>', '<', '!', '@', '#', '%', '&', '*', '+', '-', '=', '>', '<', '|', '/', '\\', '?', '^'};

void xor_shift(unsigned int *seed) {
    unsigned int mask = 1 << XOR_SHIFT_ROUNDS;
    unsigned int xor_key = 0xDEADBEEF;

    *seed ^= xor_key;
    *seed = (*seed & mask) | (*seed >> (32 - XOR_SHIFT_ROUNDS));
}

int get_alien_char_index(char english_char) {
    int index;

    if (isalpha(english_char)) {
        index = english_char - 'A' + 10;
        if (isupper(english_char)) index += 14;
    } else if (english_char == ' ') {
        index = ALIEN_ALPHABET_SIZE - 1;
    } else {
        index = english_char;
    }

    return index;
}

void translate_english_to_alien(char *english_phrase, char *alien_translation, unsigned int *seed) {
    int i, index, j;
    int alien_phrase_length = 0;

    for (i = 0; english_phrase[i] != '\0'; i++) {
        index = get_alien_char_index(english_phrase[i]);
        alien_translation[alien_phrase_length++] = alien_alphabet[index];
    }

    xor_shift(seed);
    for (i = 0; i < alien_phrase_length; i++) {
        j = (*seed % ALIEN_ALPHABET_SIZE);
        swap(&alien_translation[i], &alien_alphabet[j]);
        xor_shift(seed);
    }
}

void swap(char *a, char *b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    char english_phrase[100];
    char alien_translation[100];
    unsigned int seed = 0xDEADBEEF;

    printf("Enter an English phrase: ");
    scanf("%s", english_phrase);

    translate_english_to_alien(english_phrase, alien_translation, &seed);

    printf("Alien translation: ");
    for (int i = 0; alien_translation[i] != '\0'; i++) {
        printf("%c", alien_translation[i]);
    }
    printf("\n");

    return 0;
}