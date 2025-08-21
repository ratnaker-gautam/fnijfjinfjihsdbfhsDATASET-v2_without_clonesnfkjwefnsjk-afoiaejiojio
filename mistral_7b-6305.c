//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define WORD_LEN 50
#define DICTIONARY_SIZE 50000

typedef struct Word {
    char str[WORD_LEN];
    bool is_valid;
} Word;

Word dictionary[DICTIONARY_SIZE];

void load_dictionary() {
    FILE *fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open dictionary file.\n");
        exit(1);
    }

    int i = 0;
    while (fscanf(fp, "%s", dictionary[i].str) != EOF) {
        i++;
        int len = strlen(dictionary[i].str);
        if (len > WORD_LEN - 1) {
            printf("Warning: Word %s is too long.\n", dictionary[i].str);
            i--; // remove this word
            continue;
        }
        dictionary[i].is_valid = true;
    }

    fclose(fp);
}

bool is_valid_word(char *word) {
    int i;
    for (i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcmp(word, dictionary[i].str) == 0 && dictionary[i].is_valid) {
            return true;
        }
    }
    return false;
}

void check_spelling(char *input) {
    char *token = strtok(input, " ");
    bool first_error = true;

    while (token != NULL) {
        if (!is_valid_word(token)) {
            if (first_error) {
                printf("Misspelled words found:\n");
                first_error = false;
            }
            printf("%s\n", token);
        }
        token = strtok(NULL, " ");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    load_dictionary();

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Unable to open input file.\n");
        return 1;
    }

    char input[1024];
    while (fgets(input, sizeof(input), fp) != NULL) {
        check_spelling(input);
    }

    fclose(fp);

    return 0;
}