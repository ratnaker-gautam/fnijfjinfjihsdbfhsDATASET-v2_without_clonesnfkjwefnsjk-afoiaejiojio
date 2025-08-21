//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

typedef struct {
    word_count_t words[MAX_DICTIONARY_SIZE];
    int size;
} dictionary_t;

void add_word(dictionary_t *dict, char *word) {
    int i;
    for (i = 0; i < dict->size; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            dict->words[i].count++;
            return;
        }
    }
    if (dict->size >= MAX_DICTIONARY_SIZE) {
        printf("Dictionary is full!\n");
        return;
    }
    strcpy(dict->words[dict->size].word, word);
    dict->words[dict->size].count = 1;
    dict->size++;
}

int is_word(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

void spell_check(dictionary_t *dict, char *filename) {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    char line[100];
    int i, j;
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), file)!= NULL) {
        i = 0;
        while ((j = strcspn(line, ",.?!;:-\"'"))!= strlen(line)) {
            strncpy(word, &line[i], j - i);
            word[j - i] = '\0';
            if (is_word(word)) {
                add_word(dict, word);
            }
            i = j + 1;
        }
    }
    fclose(file);
}

void print_dictionary(dictionary_t *dict) {
    int i;
    for (i = 0; i < dict->size; i++) {
        printf("%s %d\n", dict->words[i].word, dict->words[i].count);
    }
}

void main() {
    dictionary_t dict;
    dict.size = 0;
    add_word(&dict, "hello");
    add_word(&dict, "world");
    add_word(&dict, "apple");
    add_word(&dict, "banana");
    spell_check(&dict, "test.txt");
    print_dictionary(&dict);
}