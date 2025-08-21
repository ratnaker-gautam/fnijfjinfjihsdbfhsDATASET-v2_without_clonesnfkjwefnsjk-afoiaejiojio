//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: interoperable
/*
 * SpellChecker.c
 * A unique C Spell checking example program in an interoperable style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

int is_word(const char *word) {
    int len = strlen(word);
    if (len < 1 || len > MAX_WORD_LENGTH) {
        return 0;
    }

    int i;
    for (i = 0; i < len; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }

    return 1;
}

int is_valid_sentence(const char *sentence) {
    int len = strlen(sentence);
    if (len < 1 || len > MAX_SENTENCE_LENGTH) {
        return 0;
    }

    int i;
    for (i = 0; i < len; i++) {
        if (!isalpha(sentence[i]) && !isspace(sentence[i])) {
            return 0;
        }
    }

    return 1;
}

int is_unique_word(const char *word, const char *sentence) {
    int len = strlen(sentence);
    int i;
    for (i = 0; i < len; i++) {
        if (strcmp(word, sentence + i) == 0) {
            return 0;
        }
    }

    return 1;
}

int spell_check(const char *sentence) {
    int len = strlen(sentence);
    int i;
    for (i = 0; i < len; i++) {
        const char *word = sentence + i;
        if (!is_word(word)) {
            return 0;
        }

        if (!is_unique_word(word, sentence)) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH + 1];
    scanf("%[^\n]%*c", sentence);

    if (!is_valid_sentence(sentence)) {
        printf("Invalid sentence.\n");
        return 1;
    }

    if (spell_check(sentence)) {
        printf("The sentence is spelled correctly.\n");
    } else {
        printf("The sentence is not spelled correctly.\n");
    }

    return 0;
}