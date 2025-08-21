//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

void load_dictionary(Dictionary *dict) {
    FILE *fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error: failed to open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fscanf(fp, "%s", line)!= EOF) {
        if (dict->size >= MAX_DICTIONARY_SIZE) {
            printf("Error: dictionary is full.\n");
            exit(1);
        }

        Word w;
        strcpy(w.word, line);
        w.is_correct = true;
        dict->words[dict->size++] = w;
    }

    fclose(fp);
}

void spell_check(Dictionary *dict, char *text) {
    char word[MAX_WORD_LENGTH];
    int i = 0;
    while (i < strlen(text)) {
        if (isspace(text[i])) {
            if (i > 0 &&!isspace(text[i - 1])) {
                word[strcspn(text + i, " ")] = '\0';
                check_word(dict, word);
            }
            i++;
        } else {
            word[strcspn(text + i, " ")] = '\0';
            check_word(dict, word);
            i += strlen(word) - 1;
        }
    }
}

void check_word(Dictionary *dict, char *word) {
    int i = 0;
    while (i < dict->size && strcmp(dict->words[i].word, word)!= 0) {
        i++;
    }

    if (i == dict->size) {
        printf("%s is not in the dictionary.\n", word);
    }
}

int main() {
    Dictionary dict;
    load_dictionary(&dict);

    char text[10000];
    printf("Enter text to spell check: ");
    fgets(text, sizeof(text), stdin);

    spell_check(&dict, text);

    return 0;
}