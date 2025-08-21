//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int num_words;
} Dictionary;

void load_dictionary(Dictionary* dict, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open dictionary file.\n");
        exit(1);
    }

    char buffer[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", buffer)!= EOF) {
        Word word = {.word = buffer,.is_correct = true };
        dict->words[dict->num_words++] = word;
    }

    fclose(file);
}

void unload_dictionary(Dictionary* dict) {
    for (int i = 0; i < dict->num_words; i++) {
        free(dict->words[i].word);
    }
    dict->num_words = 0;
}

bool is_correct_word(Dictionary* dict, const char* word) {
    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].is_correct;
        }
    }
    return false;
}

void spell_check(Dictionary* dict, const char* word) {
    bool is_correct = is_correct_word(dict, word);

    if (is_correct) {
        printf("%s is spelled correctly.\n", word);
    } else {
        printf("%s is spelled incorrectly.\n", word);
    }
}

int main() {
    Dictionary dict = {.words = { 0 },.num_words = 0 };

    load_dictionary(&dict, "dictionary.txt");

    char word[MAX_WORD_LENGTH];
    while (true) {
        printf("Enter a word to check (or type 'exit' to quit): ");
        scanf("%s", word);

        if (strcmp(word, "exit") == 0) {
            break;
        }

        spell_check(&dict, word);
    }

    unload_dictionary(&dict);

    return 0;
}