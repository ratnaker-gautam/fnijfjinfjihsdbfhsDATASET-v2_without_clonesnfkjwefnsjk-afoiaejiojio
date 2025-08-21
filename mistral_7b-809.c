//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define WORDS_COUNT 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int is_valid;
} word_t;

void check_word(word_t words[], int start, int end, char *word) {
    if (start > end)
        return;

    char c = word[start];
    int i;

    for (i = 0; i < WORDS_COUNT; i++) {
        if (words[i].is_valid && strcmp(words[i].word, word) == 0) {
            strcpy(word + start, words[i].word + start);
            check_word(words, start + strlen(words[i].word), end, word);
            return;
        }
    }

    words[i++].is_valid = 0;
    strcpy(words[i].word, word);

    check_word(words, start + 1, end, word);
}

void spell_check(char *str) {
    word_t words[WORDS_COUNT];
    int i;

    for (i = 0; i < WORDS_COUNT; i++) {
        words[i].is_valid = 1;
    }

    char word[MAX_WORD_LEN];
    int last_space = -1;

    for (int i = 0; str[i]; i++) {
        if (isspace(str[i])) {
            if (last_space == -1) {
                word[0] = '\0';
            } else {
                word[last_space + 1] = '\0';
            }
            last_space = i;
            continue;
        }

        if (last_space != -1) {
            strcpy(word + last_space + 1, &str[i]);
        }

        check_word(words, 0, strlen(word) - 1, word);
    }

    if (last_space != -1) {
        strcpy(word + last_space + 1, &str[i]);
        check_word(words, 0, strlen(word) - 1, word);
    }

    for (i = 0; i < WORDS_COUNT; i++) {
        if (!words[i].is_valid) {
            printf("Error: Unknown word: %s\n", words[i].word);
        }
    }
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog. The quack of the duck is a unique sound.";
    spell_check(str);
    return 0;
}