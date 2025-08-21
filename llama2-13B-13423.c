//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <assert.h>

#define MAX_WORD_LENGTH 50
#define MAX_DICTIONARY_SIZE 10000
#define MAX_MISSES 10

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} word_t;

typedef struct {
    word_t words[MAX_DICTIONARY_SIZE];
    int size;
} dictionary_t;

void init_dictionary(dictionary_t *dict) {
    int i;
    for (i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        dict->words[i].word[0] = '\0';
        dict->words[i].count = 0;
    }
}

void add_word(dictionary_t *dict, char *word) {
    int i;
    for (i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            dict->words[i].count++;
            return;
        }
    }
    if (i == MAX_DICTIONARY_SIZE) {
        printf("Dictionary full, cannot add word %s\n", word);
        return;
    }
    strcpy(dict->words[i].word, word);
    dict->words[i].count = 1;
}

int check_word(dictionary_t *dict, char *word) {
    int i;
    for (i = 0; i < MAX_DICTIONARY_SIZE; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].count;
        }
    }
    return 0;
}

int main() {
    dictionary_t dict;
    char word[MAX_WORD_LENGTH + 1];
    int misses = 0;

    srand(time(NULL));

    init_dictionary(&dict);

    while (1) {
        printf("Enter a word: ");
        fgets(word, MAX_WORD_LENGTH, stdin);
        word[strcspn(word, "\n")] = '\0';

        if (check_word(&dict, word)) {
            printf("Word %s is in the dictionary\n", word);
        } else {
            add_word(&dict, word);
            printf("Word %s added to the dictionary\n", word);
        }

        if (misses++ > MAX_MISSES) {
            break;
        }
    }

    return 0;
}