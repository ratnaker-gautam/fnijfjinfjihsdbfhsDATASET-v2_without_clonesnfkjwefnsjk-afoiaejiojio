//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int num_words;
} Dictionary;

void initialize_dictionary(Dictionary* dictionary) {
    dictionary->num_words = 0;
}

void add_word(Dictionary* dictionary, char* word) {
    if (dictionary->num_words >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full. Cannot add more words.\n");
        return;
    }

    strcpy(dictionary->words[dictionary->num_words].word, word);
    dictionary->words[dictionary->num_words].is_correct = true;
    dictionary->num_words++;
}

bool is_correct_word(Dictionary* dictionary, char* word) {
    for (int i = 0; i < dictionary->num_words; i++) {
        if (strcmp(dictionary->words[i].word, word) == 0 && dictionary->words[i].is_correct) {
            return true;
        }
    }

    return false;
}

void load_dictionary(Dictionary* dictionary, char* filename) {
    FILE* file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error: could not open dictionary file.\n");
        return;
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        add_word(dictionary, word);
    }

    fclose(file);
}

void spell_check(Dictionary* dictionary, char* filename) {
    FILE* file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error: could not open file for spell checking.\n");
        return;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (!is_correct_word(dictionary, word)) {
                printf("Possible spelling error: %s\n", word);
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

int main() {
    Dictionary dictionary;
    initialize_dictionary(&dictionary);

    load_dictionary(&dictionary, "dictionary.txt");

    spell_check(&dictionary, "document.txt");

    return 0;
}