//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000
#define HASH_FUNCTION(word) (hash(word) % MAX_DICTIONARY_SIZE)

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

int hash(char *word) {
    int hash_value = 0;
    while (*word) {
        hash_value = (hash_value * 31) ^ tolower(*word++);
    }
    return hash_value;
}

void add_word(Dictionary *dict, char *word) {
    int index = HASH_FUNCTION(word);
    Word *entry = &dict->words[index];
    while (entry->word[0]!= '\0') {
        if (strcmp(entry->word, word) == 0) {
            entry->is_correct = true;
            return;
        }
        entry++;
        index = (index + 1) % MAX_DICTIONARY_SIZE;
    }
    strcpy(entry->word, word);
    entry->is_correct = false;
    dict->size++;
}

bool is_correct(Dictionary *dict, char *word) {
    int index = HASH_FUNCTION(word);
    Word *entry = &dict->words[index];
    while (entry->word[0]!= '\0') {
        if (strcmp(entry->word, word) == 0) {
            return entry->is_correct;
        }
        entry++;
        index = (index + 1) % MAX_DICTIONARY_SIZE;
    }
    return false;
}

int main() {
    Dictionary dict;
    dict.size = 0;
    add_word(&dict, "hello");
    add_word(&dict, "world");
    add_word(&dict, "foo");
    add_word(&dict, "bar");

    char text[] = "Hello, world! This is a test of the spell checker.";
    char *word = strtok(text, " ");
    while (word!= NULL) {
        if (!is_correct(&dict, word)) {
            printf("Possible spelling mistake: %s\n", word);
        }
        word = strtok(NULL, " ");
    }

    return 0;
}