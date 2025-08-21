//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int num_words;
} Dictionary;

void init_dictionary(Dictionary *dict) {
    dict->num_words = 0;
}

void add_word(Dictionary *dict, const char *word) {
    if (dict->num_words >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full.\n");
        return;
    }

    Word new_word = {.word = word,.is_correct = true };
    strcpy(dict->words[dict->num_words].word, word);
    dict->num_words++;
}

bool is_word_correct(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].is_correct;
        }
    }

    return false;
}

void spell_check(const char *filename, Dictionary *dict) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file '%s'.\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH + 1];
    while (fscanf(file, "%s", word) == 1) {
        if (is_word_correct(dict, word)) {
            continue;
        }

        printf("'%s' may be misspelled.\n", word);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    Dictionary dict;
    init_dictionary(&dict);

    FILE *dict_file = fopen(argv[1], "r");
    if (dict_file == NULL) {
        printf("Could not open dictionary file '%s'.\n", argv[1]);
        return 1;
    }

    char word[MAX_WORD_LENGTH + 1];
    while (fscanf(dict_file, "%s", word) == 1) {
        add_word(&dict, word);
    }

    fclose(dict_file);

    spell_check(argv[2], &dict);

    return 0;
}