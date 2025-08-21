//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: calm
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
    int num_words;
} Dictionary;

void load_dictionary(Dictionary* dict, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error loading dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            Word w;
            strcpy(w.word, word);
            w.is_correct = true;
            if (dict->num_words >= MAX_DICTIONARY_SIZE) {
                printf("Dictionary is full.\n");
                exit(1);
            }
            dict->words[dict->num_words++] = w;
            word = strtok(NULL, " ");
        }
    }

    fclose(file);
}

void check_word(const char* word, Dictionary* dict) {
    char lower_word[MAX_WORD_LENGTH];
    strcpy(lower_word, word);
    for (int i = 0; i < strlen(lower_word); i++) {
        lower_word[i] = tolower(lower_word[i]);
    }

    Word* match = NULL;
    for (int i = 0; i < dict->num_words; i++) {
        if (strcmp(dict->words[i].word, lower_word) == 0) {
            match = &dict->words[i];
            break;
        }
    }

    if (match!= NULL) {
        printf("%s is spelled correctly.\n", word);
    } else {
        printf("%s is spelled incorrectly.\n", word);
    }
}

int main() {
    Dictionary dict;
    load_dictionary(&dict, "dictionary.txt");

    char word[MAX_WORD_LENGTH];
    while (true) {
        printf("Enter a word to check (or type 'exit' to quit): ");
        scanf("%s", word);

        if (strcmp(word, "exit") == 0) {
            break;
        }

        check_word(word, &dict);
    }

    return 0;
}