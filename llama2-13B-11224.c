//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

void spell_check(char *word);
void recursive_spell_check(char *sentence);

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    recursive_spell_check(sentence);

    return 0;
}

void spell_check(char *word) {
    int i, j;
    char c;

    for (i = 0; word[i] != '\0'; i++) {
        c = word[i];

        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            continue;
        }

        for (j = i + 1; word[j] != '\0'; j++) {
            if (word[j] == 'a' || word[j] == 'e' || word[j] == 'i' || word[j] == 'o' || word[j] == 'u') {
                word[j] = ' ';
            }
        }
    }

    printf("Corrected word: %s\n", word);
}

void recursive_spell_check(char *sentence) {
    int i, j;
    char c;

    for (i = 0; sentence[i] != '\0'; i++) {
        c = sentence[i];

        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            continue;
        }

        for (j = i + 1; sentence[j] != '\0'; j++) {
            if (sentence[j] == 'a' || sentence[j] == 'e' || sentence[j] == 'i' || sentence[j] == 'o' || sentence[j] == 'u') {
                sentence[j] = ' ';
            }
        }

        recursive_spell_check(sentence + i);
    }
}