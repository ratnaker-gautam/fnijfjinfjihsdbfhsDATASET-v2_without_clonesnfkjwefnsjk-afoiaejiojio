//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdarg.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 30
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int num_words;
} Dictionary;

void add_word(Dictionary* dict, const char* word) {
    if (dict->num_words >= MAX_DICTIONARY_SIZE) {
        fprintf(stderr, "Dictionary is full!\n");
        exit(1);
    }
    strcpy(dict->words[dict->num_words].word, word);
    dict->words[dict->num_words].is_correct = true;
    dict->num_words++;
}

bool is_word_in_dict(Dictionary* dict, const char* word) {
    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].is_correct;
        }
    }
    return false;
}

void suggest_correct_word(Dictionary* dict, const char* word) {
    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            printf("Did you mean \"%s\"?\n", dict->words[i].word);
            break;
        }
    }
}

int main(int argc, char** argv) {
    Dictionary dict = { 0 };
    add_word(&dict, "hello");
    add_word(&dict, "world");
    add_word(&dict, "programming");

    char input_buffer[1000];
    printf("Enter text to spell check:\n");
    fgets(input_buffer, sizeof(input_buffer), stdin);
    char* input_str = strtok(input_buffer, " ");
    while (input_str!= NULL) {
        bool is_correct = is_word_in_dict(&dict, input_str);
        if (!is_correct) {
            suggest_correct_word(&dict, input_str);
        }
        input_str = strtok(NULL, " ");
    }
    return 0;
}