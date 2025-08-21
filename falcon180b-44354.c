//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
    char word[MAX_WORD_LEN];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int num_words;
} Dictionary;

Dictionary load_dictionary(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: cannot open dictionary file.\n");
        exit(1);
    }

    Dictionary dict = {0};

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char* word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            Word w = {0};
            strcpy(w.word, word);
            w.is_correct = true;

            if (dict.num_words >= MAX_DICTIONARY_SIZE) {
                printf("Error: dictionary is full.\n");
                exit(1);
            }

            dict.words[dict.num_words++] = w;

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);
    return dict;
}

bool is_word_correct(const char* word) {
    int len = strlen(word);
    if (len <= 2 || len > MAX_WORD_LEN) {
        return false;
    }

    for (int i = 0; i < len; i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }

    return true;
}

int main() {
    Dictionary dict = load_dictionary("dictionary.txt");

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, stdin)!= NULL) {
        char* word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (is_word_correct(word)) {
                bool is_correct = false;
                for (int i = 0; i < dict.num_words; i++) {
                    if (strcmp(dict.words[i].word, word) == 0) {
                        is_correct = true;
                        break;
                    }
                }

                if (!is_correct) {
                    printf("%s\n", word);
                }
            }

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    return 0;
}