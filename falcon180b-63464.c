//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

void load_dictionary(Word *dictionary) {
    FILE *fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error loading dictionary\n");
        exit(1);
    }

    int count = 0;
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        if (count >= MAX_WORDS) {
            fprintf(stderr, "Dictionary too large\n");
            exit(1);
        }
        strcpy(dictionary[count].word, line);
        dictionary[count].is_correct = true;
        count++;
    }

    fclose(fp);
}

bool is_correct_word(char *word, Word *dictionary) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        return false;
    }

    for (int i = 0; i < len; i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            return true;
        }
    }

    return false;
}

void correct_word(char *word, Word *dictionary) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        return;
    }

    for (int i = 0; i < len; i++) {
        if (!isalpha(word[i])) {
            return;
        }
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            return;
        }
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            dictionary[i].is_correct = true;
            return;
        }
    }
}

void output_errors(char *text, Word *dictionary) {
    char word[MAX_WORD_LENGTH];
    int pos = 0;

    while (pos < strlen(text)) {
        strncpy(word, &text[pos], MAX_WORD_LENGTH);
        word[MAX_WORD_LENGTH - 1] = '\0';

        if (!is_correct_word(word, dictionary)) {
            printf("Error: %s\n", word);
        }

        pos += MAX_WORD_LENGTH;
    }
}

int main() {
    Word dictionary[MAX_WORDS];
    load_dictionary(dictionary);

    char text[MAX_WORD_LENGTH];
    printf("Enter text to check: ");
    fgets(text, MAX_WORD_LENGTH, stdin);

    output_errors(text, dictionary);

    return 0;
}