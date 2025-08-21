//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

void spell_check(char *word, char *sentence);
void recursive_spell_check(char *word, char *sentence, int depth);

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    printf("Enter a word to check: ");
    fgets(word, MAX_WORD_LENGTH, stdin);

    recursive_spell_check(word, sentence, 0);

    return 0;
}

void spell_check(char *word, char *sentence) {
    int i, j;
    char c;

    for (i = 0; word[i] != '\0'; i++) {
        c = word[i];

        if (isalpha(c)) {
            for (j = 0; j < strlen(word); j++) {
                if (word[j] == c) {
                    word[j] = toupper(c);
                    break;
                }
            }
        }
    }

    if (strcmp(word, sentence) == 0) {
        printf("Word %s is spelled correctly.\n", word);
    } else {
        printf("Word %s is misspelled. Corrected to %s.\n", word, sentence);
    }
}

void recursive_spell_check(char *word, char *sentence, int depth) {
    int i, j;
    char c;

    if (depth == 0) {
        spell_check(word, sentence);
        return;
    }

    for (i = 0; word[i] != '\0'; i++) {
        c = word[i];

        if (isalpha(c)) {
            for (j = 0; j < strlen(word); j++) {
                if (word[j] == c) {
                    word[j] = toupper(c);
                    break;
                }
            }
        }
    }

    if (strcmp(word, sentence) == 0) {
        printf("Word %s is spelled correctly.\n", word);
    } else {
        printf("Word %s is misspelled. Corrected to %s.\n", word, sentence);
    }

    if (depth > 0) {
        recursive_spell_check(word, sentence, depth - 1);
    }
}