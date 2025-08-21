//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} word_data;

typedef struct {
    word_data words[MAX_DICTIONARY_SIZE];
    int num_words;
} dictionary;

void initialize_dictionary(dictionary* dict) {
    dict->num_words = 0;
}

void add_word(dictionary* dict, char* word, bool is_correct) {
    if (dict->num_words >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full. Cannot add more words.\n");
        return;
    }
    strcpy(dict->words[dict->num_words].word, word);
    dict->words[dict->num_words].is_correct = is_correct;
    dict->num_words++;
}

bool is_word_correct(dictionary* dict, char* word) {
    int i;
    for (i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].is_correct;
        }
    }
    return false;
}

void print_dictionary(dictionary* dict) {
    int i;
    for (i = 0; i < dict->num_words; i++) {
        printf("%s %s\n", dict->words[i].word, dict->words[i].is_correct? "correct" : "incorrect");
    }
}

int main() {
    FILE* fp;
    char line[100];
    char* word;
    char* correct_word;
    bool is_correct;
    dictionary dict;
    initialize_dictionary(&dict);

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Cannot open dictionary file.\n");
        return 1;
    }

    while (fgets(line, 100, fp)!= NULL) {
        word = strtok(line, " ");
        correct_word = strtok(NULL, " ");
        is_correct = (strcmp(word, correct_word) == 0)? true : false;
        add_word(&dict, word, is_correct);
    }

    fclose(fp);

    fp = fopen("text.txt", "r");
    if (fp == NULL) {
        printf("Cannot open text file.\n");
        return 1;
    }

    while (fgets(line, 100, fp)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            if (!is_word_correct(&dict, word)) {
                printf("%s is not a valid word\n", word);
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    print_dictionary(&dict);

    return 0;
}