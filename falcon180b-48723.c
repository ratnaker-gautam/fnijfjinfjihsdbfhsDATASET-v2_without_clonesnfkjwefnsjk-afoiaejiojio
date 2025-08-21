//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} WordCheck;

typedef struct {
    WordCheck words[MAX_DICTIONARY_SIZE];
    int num_words;
} Dictionary;

void load_dictionary(Dictionary* dict, FILE* fp) {
    char line[MAX_WORD_LENGTH];
    while (fscanf(fp, "%s", line)!= EOF) {
        if (dict->num_words >= MAX_DICTIONARY_SIZE) {
            printf("Dictionary is full.\n");
            exit(1);
        }
        strcpy(dict->words[dict->num_words].word, line);
        dict->words[dict->num_words].is_correct = true;
        dict->num_words++;
    }
}

void check_word(const char* word, Dictionary* dict) {
    int i;
    for (i = 0; i < dict->num_words; i++) {
        if (strcmp(word, dict->words[i].word) == 0) {
            printf("%s is correct.\n", word);
            return;
        }
    }
    printf("%s is not in the dictionary.\n", word);
}

int main() {
    Dictionary dict;
    dict.num_words = 0;
    FILE* fp;
    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Cannot open dictionary file.\n");
        exit(1);
    }
    load_dictionary(&dict, fp);
    fclose(fp);

    char word[MAX_WORD_LENGTH];
    while (true) {
        printf("Enter a word to check (or type 'exit' to quit): ");
        fgets(word, MAX_WORD_LENGTH, stdin);
        if (strcmp(word, "exit") == 0) {
            break;
        }
        check_word(word, &dict);
    }

    return 0;
}