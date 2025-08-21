//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} WordInfo;

typedef struct {
    WordInfo words[MAX_DICTIONARY_SIZE];
    int word_count;
} Dictionary;

void init_dictionary(Dictionary *dict) {
    dict->word_count = 0;
}

void add_word(Dictionary *dict, char *word, bool is_correct) {
    if (dict->word_count >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full!\n");
        return;
    }

    strcpy(dict->words[dict->word_count].word, word);
    dict->words[dict->word_count].is_correct = is_correct;
    dict->word_count++;
}

bool is_word_correct(Dictionary *dict, char *word) {
    for (int i = 0; i < dict->word_count; i++) {
        if (strcmp(dict->words[i].word, word) == 0 && dict->words[i].is_correct) {
            return true;
        }
    }
    return false;
}

void spell_check(Dictionary *dict, FILE *fp) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(fp, "%s", word)!= EOF) {
        if (!is_word_correct(dict, word)) {
            printf("%s is not in the dictionary.\n", word);
        }
    }
}

int main() {
    Dictionary dict;
    init_dictionary(&dict);

    add_word(&dict, "hello", true);
    add_word(&dict, "world", true);
    add_word(&dict, "spell", true);
    add_word(&dict, "check", true);
    add_word(&dict, "program", true);
    add_word(&dict, "example", true);

    FILE *fp = fopen("text.txt", "r");
    if (fp == NULL) {
        printf("Could not open file.\n");
        return 1;
    }

    spell_check(&dict, fp);

    fclose(fp);
    return 0;
}