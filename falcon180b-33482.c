//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define DICTIONARY_FILE "dictionary.txt"
#define MAX_DICTIONARY_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_WORDS];
    int num_words;
} Dictionary;

void load_dictionary(Dictionary* dict) {
    FILE* fp = fopen(DICTIONARY_FILE, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    int num_words = 0;
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        if (num_words >= MAX_DICTIONARY_WORDS) {
            printf("Error: dictionary is full.\n");
            exit(1);
        }
        strcpy(dict->words[num_words].word, line);
        dict->words[num_words].is_correct = true;
        num_words++;
    }

    fclose(fp);
    dict->num_words = num_words;
}

void spell_check(Dictionary* dict, char* word) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        printf("Error: word is too long.\n");
        return;
    }

    Word* w = dict->words;
    while (w->is_correct && strcmp(w->word, word)!= 0) {
        w++;
    }

    if (!w->is_correct) {
        printf("Error: %s is not in the dictionary.\n", word);
    }
}

int main() {
    Dictionary dict;
    load_dictionary(&dict);

    char word[MAX_WORD_LENGTH];
    while (true) {
        printf("Enter a word to check: ");
        fgets(word, MAX_WORD_LENGTH, stdin);

        spell_check(&dict, word);
    }

    return 0;
}