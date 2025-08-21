//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PHRASE_LENGTH 50
#define SYMBOLS_COUNT 10

char symbols[SYMBOLS_COUNT][3] = { "!%", "&*", "@#", "$%", "^&", "*%", "%$", "#@", "@!", "&*" };

int main() {
    srand(time(NULL));

    char english_phrase[MAX_PHRASE_LENGTH];
    char alien_phrase[MAX_PHRASE_LENGTH];

    printf("Enter an English phrase to translate (max. %d characters): ", MAX_PHRASE_LENGTH);
    fgets(english_phrase, MAX_PHRASE_LENGTH, stdin);
    english_phrase[strcspn(english_phrase, "\n")] = '\0';

    int english_phrase_length = strlen(english_phrase);

    for (int i = 0; i < english_phrase_length; i++) {
        if (english_phrase[i] >= 'A' && english_phrase[i] <= 'Z') {
            english_phrase[i] += 32;
        }
    }

    int alien_phrase_length = 0;

    for (int i = 0; i < english_phrase_length; i++) {
        alien_phrase[alien_phrase_length++] = symbols[rand() % SYMBOLS_COUNT][rand() % strlen(symbols[rand() % SYMBOLS_COUNT])];

        if (english_phrase[i] == ' ') {
            alien_phrase[alien_phrase_length++] = ' ';
            continue;
        }

        if (english_phrase[i] >= 'a' && english_phrase[i] <= 'z') {
            alien_phrase[alien_phrase_length++] = english_phrase[i] + rand() % 3;
        } else if (english_phrase[i] == ' ') {
            alien_phrase[alien_phrase_length++] = ' ';
        } else if (english_phrase[i] == '\'' || english_phrase[i] == '\'' || english_phrase[i] == '`') {
            alien_phrase[alien_phrase_length++] = symbols[rand() % SYMBOLS_COUNT][0];
        } else {
            alien_phrase[alien_phrase_length++] = symbols[rand() % SYMBOLS_COUNT][rand() % strlen(symbols[rand() % SYMBOLS_COUNT])];
        }
    }

    alien_phrase[alien_phrase_length] = '\0';

    printf("English phrase: %s\n", english_phrase);
    printf("Alien phrase: %s\n", alien_phrase);

    return 0;
}