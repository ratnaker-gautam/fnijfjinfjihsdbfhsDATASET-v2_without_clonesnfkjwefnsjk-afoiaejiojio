//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 64

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        fprintf(stderr, "Too many words\n");
        exit(1);
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void check_spelling(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            printf("%s is correct\n", word);
            return;
        }
    }
    printf("%s is misspelled\n", word);
}

int main() {
    char word[MAX_WORD_LEN];
    while (fgets(word, MAX_WORD_LEN, stdin)!= NULL) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                fprintf(stderr, "Invalid character in word: %s\n", word);
                exit(1);
            }
        }
        add_word(word);
    }
    while (fgets(word, MAX_WORD_LEN, stdin)!= NULL) {
        check_spelling(word);
    }
    return 0;
}