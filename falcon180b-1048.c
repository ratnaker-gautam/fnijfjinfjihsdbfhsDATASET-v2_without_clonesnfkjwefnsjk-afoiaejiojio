//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LEN 100
#define MAX_DICT_SIZE 100000

typedef struct {
    char word[MAX_WORD_LEN];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICT_SIZE];
    int num_words;
} Dictionary;

void load_dictionary(Dictionary* dict, char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LEN];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* word = strtok(line, " \t\r\n\f\v");
        while (word!= NULL) {
            Word w;
            strncpy(w.word, word, MAX_WORD_LEN);
            w.word[MAX_WORD_LEN-1] = '\0';
            w.is_correct = true;
            dict->num_words++;

            int i;
            for (i = 0; i < dict->num_words - 1; i++) {
                if (strcmp(dict->words[i].word, w.word) == 0) {
                    w.is_correct = false;
                    break;
                }
            }

            if (w.is_correct) {
                dict->words[dict->num_words - 1] = w;
            }

            word = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(fp);
}

void check_spelling(Dictionary* dict, char* word) {
    Word* match = NULL;
    int i;
    for (i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            match = &dict->words[i];
            break;
        }
    }

    if (match == NULL) {
        printf("Unknown word: %s\n", word);
    } else if (match->is_correct == false) {
        printf("Incorrect word: %s\n", word);
    }
}

int main(int argc, char** argv) {
    if (argc < 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    Dictionary dict;
    load_dictionary(&dict, argv[1]);

    FILE* fp = fopen(argv[2], "r");
    if (fp == NULL) {
        printf("Error: could not open text file.\n");
        exit(1);
    }

    char line[MAX_WORD_LEN];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* word = strtok(line, " \t\r\n\f\v");
        while (word!= NULL) {
            check_spelling(&dict, word);
            word = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(fp);
    return 0;
}