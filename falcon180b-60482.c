//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LEN 20
#define MAX_DICT_SIZE 1000

typedef struct {
    char word[MAX_WORD_LEN];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICT_SIZE];
    int num_words;
} Dictionary;

void init_dict(Dictionary* dict);
bool is_correct(Dictionary* dict, char* word);
void add_word(Dictionary* dict, char* word);

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[100];
    Dictionary dict;
    init_dict(&dict);

    while (fgets(line, sizeof(line), file)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            if (!is_correct(&dict, word)) {
                printf("Possible spelling mistake: %s\n", word);
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(file);
    return 0;
}

void init_dict(Dictionary* dict) {
    dict->num_words = 0;
    memset(dict->words, 0, sizeof(Word) * MAX_DICT_SIZE);
}

bool is_correct(Dictionary* dict, char* word) {
    int len = strlen(word);
    if (len > MAX_WORD_LEN) {
        return false;
    }

    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return true;
        }
    }

    return false;
}

void add_word(Dictionary* dict, char* word) {
    int len = strlen(word);
    if (len > MAX_WORD_LEN) {
        return;
    }

    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return;
        }
    }

    strcpy(dict->words[dict->num_words].word, word);
    dict->words[dict->num_words].is_correct = true;
    dict->num_words++;
}