//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: enthusiastic
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICTIONARY_SIZE 10000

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
        printf("Error loading dictionary file\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", line)!= EOF) {
        Word word = {.word = line,.is_correct = true };
        dict->words[dict->num_words++] = word;
    }

    fclose(file);
}

bool is_word_correct(const char* word) {
    for (int i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

int main() {
    Dictionary dict = { 0 };
    load_dictionary(&dict, "dictionary.txt");

    char sentence[MAX_WORD_LENGTH * 100];
    printf("Enter a sentence to check spelling:\n");
    fgets(sentence, sizeof(sentence), stdin);

    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        Word* word = NULL;
        for (int i = 0; i < dict.num_words; i++) {
            if (strcmp(dict.words[i].word, token) == 0) {
                word = &dict.words[i];
                break;
            }
        }

        if (word == NULL) {
            printf("%s: ", token);
            if (is_word_correct(token)) {
                printf("(unknown)\n");
            } else {
                printf("(invalid)\n");
            }
        } else {
            printf("%s: %s\n", token, word->is_correct? "correct" : "incorrect");
        }

        token = strtok(NULL, " ");
    }

    return 0;
}