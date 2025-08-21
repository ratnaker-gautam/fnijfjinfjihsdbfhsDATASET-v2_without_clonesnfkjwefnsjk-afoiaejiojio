//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 5000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

void add_word(Dictionary *dict, char *word) {
    if (dict->size >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full!\n");
        return;
    }
    strcpy(dict->words[dict->size].word, word);
    dict->words[dict->size].is_correct = true;
    dict->size++;
}

bool check_word(Dictionary *dict, char *word) {
    int i;
    for (i = 0; i < dict->size; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].is_correct;
        }
    }
    return false;
}

void print_dictionary(Dictionary *dict) {
    printf("Dictionary:\n");
    int i;
    for (i = 0; i < dict->size; i++) {
        printf("%s: %s\n", dict->words[i].word, dict->words[i].is_correct? "correct" : "incorrect");
    }
}

int main() {
    Dictionary dict;
    dict.size = 0;

    add_word(&dict, "cat");
    add_word(&dict, "dog");
    add_word(&dict, "car");
    add_word(&dict, "cart");
    add_word(&dict, "hello");
    add_word(&dict, "world");

    print_dictionary(&dict);

    char word[MAX_WORD_LENGTH];
    printf("Enter a word to check:\n");
    scanf("%s", word);

    bool is_correct = check_word(&dict, word);

    if (is_correct) {
        printf("%s is correct.\n", word);
    } else {
        printf("%s is incorrect.\n", word);
    }

    return 0;
}