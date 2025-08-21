//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int num_words;
} Dictionary;

void load_dictionary(const char* filename, Dictionary* dict) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening dictionary file!\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        line[strcspn(line, "\n")] = 0;
        Word* word = &dict->words[dict->num_words];
        strcpy(word->word, line);
        word->is_correct = true;
        dict->num_words++;
    }

    fclose(fp);
}

void check_spelling(const char* text, Dictionary* dict) {
    int i;
    char word[MAX_WORD_LENGTH];
    bool is_word_start;

    for (i = 0; text[i]!= 0; i++) {
        if (isalpha(text[i])) {
            is_word_start = true;
            strcpy(word, "");
            while (isalpha(text[i]) && strlen(word) < MAX_WORD_LENGTH - 1) {
                strcat(word, &text[i]);
                i++;
            }
            word[strlen(word) - 1] = 0;

            Word* found_word = NULL;
            for (int j = 0; j < dict->num_words; j++) {
                if (strcmp(dict->words[j].word, word) == 0) {
                    found_word = &dict->words[j];
                    break;
                }
            }

            if (found_word == NULL ||!found_word->is_correct) {
                printf("Possible spelling mistake: %s\n", word);
            }
        } else if (is_word_start) {
            is_word_start = false;
        }
    }
}

int main() {
    Dictionary dict;
    load_dictionary("dictionary.txt", &dict);

    char text[1000];
    printf("Enter text to check spelling:\n");
    fgets(text, sizeof(text), stdin);

    check_spelling(text, &dict);

    return 0;
}