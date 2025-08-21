//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void initialize_word_counts(Word* words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }
}

void add_word(Word* words, char* word) {
    int index = 0;
    while (index < MAX_WORDS && strcmp(words[index].word, word)!= 0) {
        index++;
    }
    if (index == MAX_WORDS) {
        printf("Maximum number of words reached\n");
        return;
    }
    words[index].count++;
}

void print_word_counts(Word* words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    initialize_word_counts(words);

    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char* token = strtok(input, " ");
        while (token!= NULL) {
            add_word(words, token);
            token = strtok(NULL, " ");
        }
    }

    print_word_counts(words);

    return 0;
}