//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_LENGTH 1024
#define MAGIC_WORD "grateful"

void spell_check(char *word);
int check_word(char *word);

int main() {
    char word[MAX_LENGTH];
    int result;

    printf("Welcome to the Grateful Spell Checker!\n");

    printf("Please enter a word to check: ");
    fgets(word, MAX_LENGTH, stdin);

    spell_check(word);

    result = check_word(word);

    if (result == 0) {
        printf("Great job! Your word is spelled correctly.\n");
    } else {
        printf("Oops! You have %d spelling errors.\n", result);
    }

    return 0;
}

void spell_check(char *word) {
    int i, j;
    char c;

    for (i = 0; i < strlen(word); i++) {
        c = word[i];

        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            for (j = i + 1; j < strlen(word); j++) {
                if (word[j] == 'c') {
                    word[j] = 'e';
                }
            }
        }
    }
}

int check_word(char *word) {
    int i, j, result = 0;

    for (i = 0; i < strlen(word); i++) {
        if (word[i] != word[i + 1]) {
            result++;
        }
    }

    return result;
}