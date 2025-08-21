//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

typedef struct {
    Word words[MAX_DICTIONARY_SIZE];
    int num_words;
} Dictionary;

void load_dictionary(Dictionary* dict, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", line)!= EOF) {
        Word word = {.word = line,.is_correct = true };
        dict->words[dict->num_words++] = word;
    }

    fclose(file);
}

bool is_correct_word(const char* word, const Dictionary* dict) {
    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(word, dict->words[i].word) == 0) {
            return dict->words[i].is_correct;
        }
    }

    return false;
}

void mark_incorrect_word(Dictionary* dict, int index, bool is_correct) {
    if (index >= 0 && index < dict->num_words) {
        dict->words[index].is_correct = is_correct;
    }
}

int main() {
    Dictionary dict = { 0 };
    load_dictionary(&dict, "dictionary.txt");

    char input_text[MAX_WORD_LENGTH];
    while (fgets(input_text, MAX_WORD_LENGTH, stdin)!= NULL) {
        char* word = strtok(input_text, ",.?!;:");
        while (word!= NULL) {
            if (!is_correct_word(word, &dict)) {
                printf("Possible spelling error: %s\n", word);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    return 0;
}