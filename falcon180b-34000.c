//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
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

Dictionary load_dictionary(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: could not open dictionary file '%s'\n", filename);
        exit(1);
    }

    Dictionary dict = {0};
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)) {
        char* word = strtok(line, " \n\r\t");
        while (word) {
            Word w = {0};
            strncpy(w.word, word, MAX_WORD_LENGTH);
            w.is_correct = true;
            dict.words[dict.num_words++] = w;
            word = strtok(NULL, " \n\r\t");
        }
    }

    fclose(file);
    return dict;
}

void suggest_corrections(const char* word, Dictionary dict) {
    char corrected_word[MAX_WORD_LENGTH];
    int num_corrections = 0;

    for (int i = 0; i < strlen(word); i++) {
        char c = tolower(word[i]);
        if (isalpha(c)) {
            char original_c = c;
            for (int j = 0; j < 26; j++) {
                char new_c = 'a' + j;
                if (new_c!= original_c) {
                    strncpy(corrected_word, word, i);
                    corrected_word[i] = new_c;
                    strcat(corrected_word, &word[i + 1]);

                    bool is_correct = true;
                    for (int k = 0; k < dict.num_words; k++) {
                        if (strcmp(dict.words[k].word, corrected_word) == 0) {
                            is_correct = dict.words[k].is_correct;
                            break;
                        }
                    }

                    if (is_correct) {
                        printf("%s -> %s\n", word, corrected_word);
                        num_corrections++;
                    }
                }
            }
        }
    }

    if (num_corrections == 0) {
        printf("No corrections found.\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <dictionary_file> <input_file>\n", argv[0]);
        return 1;
    }

    Dictionary dict = load_dictionary(argv[1]);
    FILE* input_file = fopen(argv[2], "r");
    if (!input_file) {
        fprintf(stderr, "Error: could not open input file '%s'\n", argv[2]);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, input_file)) {
        char* word = strtok(line, " \n\r\t");
        while (word) {
            suggest_corrections(word, dict);
            word = strtok(NULL, " \n\r\t");
        }
    }

    fclose(input_file);
    return 0;
}