//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_valid;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int size;
} Dictionary;

bool load_dictionary(Dictionary* dict, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return false;
    }

    char line[MAX_WORD_LENGTH];
    char* word;
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, " \t\n\r\f\v,.?!;:");
        while (word!= NULL) {
            Word w;
            strcpy(w.word, word);
            w.is_valid = true;
            dict->words[dict->size++] = w;
            word = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    fclose(file);
    return true;
}

bool is_word_valid(Dictionary* dict, const char* word) {
    Word* w = dict->words;
    for (int i = 0; i < dict->size; i++) {
        if (strcmp(w->word, word) == 0) {
            return w->is_valid;
        }
        w++;
    }
    return false;
}

int main() {
    Dictionary dict;
    load_dictionary(&dict, "dictionary.txt");

    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    char* word;
    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        word = strtok(line, " \t\n\r\f\v,.?!;:");
        while (word!= NULL) {
            if (!is_word_valid(&dict, word)) {
                printf("Possible misspelling: %s\n", word);
            }
            word = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    fclose(input_file);
    return 0;
}