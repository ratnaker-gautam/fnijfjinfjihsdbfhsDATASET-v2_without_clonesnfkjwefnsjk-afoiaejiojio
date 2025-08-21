//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

Word dictionary[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Dictionary is full.\n");
        return;
    }

    strncpy(dictionary[num_words].word, word, MAX_WORD_LENGTH);
    dictionary[num_words].is_correct = true;
    num_words++;
}

bool is_word_correct(char *word) {
    int i;

    for (i = 0; i < num_words; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            return dictionary[i].is_correct;
        }
    }

    return false;
}

void check_spelling(char *text) {
    char word[MAX_WORD_LENGTH];
    char *token;
    int i, j;

    token = strtok(text, " ");

    while (token!= NULL) {
        i = 0;
        while (token[i]!= '\0' && isalnum(token[i])) {
            word[i] = tolower(token[i]);
            i++;
        }
        word[i] = '\0';

        if (!is_word_correct(word)) {
            printf("Possible spelling mistake: %s\n", word);
        }

        token = strtok(NULL, " ");
    }
}

int main() {
    char text[1000];

    printf("Enter text to check spelling:\n");
    fgets(text, sizeof(text), stdin);

    check_spelling(text);

    return 0;
}