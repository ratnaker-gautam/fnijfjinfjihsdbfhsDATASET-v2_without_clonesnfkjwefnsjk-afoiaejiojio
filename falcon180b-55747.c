//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: futuristic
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

void init_dictionary(Dictionary* dict) {
    dict->num_words = 0;
}

bool load_dictionary(Dictionary* dict, char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        return false;
    }

    char line[MAX_WORD_LENGTH];
    char* word = line;
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        }
        while ((word = strtok(line, " \t\r\n"))!= NULL) {
            if (dict->num_words >= MAX_DICTIONARY_SIZE) {
                return false;
            }
            strncpy(dict->words[dict->num_words].word, word, MAX_WORD_LENGTH);
            dict->words[dict->num_words].is_correct = true;
            dict->num_words++;
        }
    }

    fclose(fp);
    return true;
}

bool is_correct_word(Dictionary* dict, char* word) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        return false;
    }

    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            return dict->words[i].is_correct;
        }
    }

    return false;
}

void print_suggestions(Dictionary* dict, char* word) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        return;
    }

    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, word) == 0) {
            continue;
        }

        int j = 0;
        while (j < len && tolower(word[j]) == tolower(dict->words[i].word[j])) {
            j++;
        }

        if (j == len) {
            printf("%s\n", dict->words[i].word);
        }
    }
}

int main() {
    Dictionary dict;
    init_dictionary(&dict);

    if (!load_dictionary(&dict, "dictionary.txt")) {
        printf("Error loading dictionary.\n");
        return 1;
    }

    char text[1000000];
    printf("Enter text to spell check: ");
    fgets(text, sizeof(text), stdin);

    char* word = strtok(text, " \t\r\n,.!?:;\"'()[]{}<>");
    while (word!= NULL) {
        if (!is_correct_word(&dict, word)) {
            printf("%s\n", word);
            print_suggestions(&dict, word);
        }
        word = strtok(NULL, " \t\r\n,.!?:;\"'()[]{}<>");
    }

    return 0;
}