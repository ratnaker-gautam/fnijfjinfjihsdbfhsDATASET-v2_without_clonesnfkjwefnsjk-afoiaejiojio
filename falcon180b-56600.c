//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_in_dictionary;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int num_words;
} Dictionary;

void init_dictionary(Dictionary* dict) {
    dict->num_words = 0;
}

void add_word(Dictionary* dict, const char* word) {
    if (dict->num_words >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full. Cannot add more words.\n");
        return;
    }

    Word new_word;
    strcpy(new_word.word, word);
    new_word.is_in_dictionary = true;

    dict->words[dict->num_words++] = new_word;
}

bool is_word_in_dictionary(const char* word, Dictionary* dict) {
    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(word, dict->words[i].word) == 0) {
            return dict->words[i].is_in_dictionary;
        }
    }

    return false;
}

void print_suggestions(const char* word, Dictionary* dict) {
    char suggestions[MAX_WORD_LENGTH];

    strcpy(suggestions, word);
    suggestions[strcspn(suggestions, "aeiouAEIOU")] = '\0';

    printf("Did you mean: %s\n", suggestions);
}

int main() {
    Dictionary dict;
    init_dictionary(&dict);

    add_word(&dict, "hello");
    add_word(&dict, "world");
    add_word(&dict, "programming");

    char input[MAX_WORD_LENGTH];
    while (fgets(input, MAX_WORD_LENGTH, stdin)) {
        char* word = strtok(input, ",.?!");

        while (word!= NULL) {
            if (!is_word_in_dictionary(word, &dict)) {
                print_suggestions(word, &dict);
            }

            word = strtok(NULL, ",.?!");
        }
    }

    return 0;
}