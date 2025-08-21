//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int num_words;
} Dictionary;

void initialize_dictionary(Dictionary* dict) {
    dict->num_words = 0;
}

void add_word(Dictionary* dict, const char* word) {
    if (dict->num_words >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full. Cannot add word.\n");
        return;
    }

    Word new_word;
    strcpy(new_word.word, word);
    new_word.is_correct = true;

    dict->words[dict->num_words++] = new_word;
}

bool check_word(const char* word, Dictionary* dict) {
    for (int i = 0; i < dict->num_words; i++) {
        Word* curr_word = &dict->words[i];
        if (strcmp(word, curr_word->word) == 0) {
            return curr_word->is_correct;
        }
    }

    return false;
}

void main() {
    Dictionary dict;
    initialize_dictionary(&dict);

    add_word(&dict, "hello");
    add_word(&dict, "world");

    char input_word[MAX_WORD_LENGTH];
    while (true) {
        printf("Enter a word to check: ");
        scanf("%s", input_word);

        if (check_word(input_word, &dict)) {
            printf("%s is correct.\n", input_word);
        } else {
            printf("%s is incorrect.\n", input_word);
        }
    }
}