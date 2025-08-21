//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Structure to hold the dictionary
typedef struct {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int count;
} Dictionary;

// Function prototypes
void loadDictionary(Dictionary *dict, const char *filename);
int checkSpelling(Dictionary *dict, char *word);
void toLowerCase(char *str);
void suggestCorrections(Dictionary *dict, char *word);
void trimNewline(char *str);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <dictionary_file>\n", argv[0]);
        return 1;
    }

    Dictionary dict = { .count = 0 };
    loadDictionary(&dict, argv[1]);

    char word[MAX_WORD_LENGTH];
    printf("Enter a word to check (or type 'exit' to quit): \n");
    while (1) {
        printf("> ");
        fgets(word, sizeof(word), stdin);
        trimNewline(word);

        if (strcmp(word, "exit") == 0) {
            break;
        }

        toLowerCase(word);
        if (checkSpelling(&dict, word)) {
            printf("'%s' is spelled correctly!\n", word);
        } else {
            printf("'%s' is misspelled.\n", word);
            suggestCorrections(&dict, word);
        }
    }

    return 0;
}

void loadDictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening dictionary file %s\n", filename);
        exit(1);
    }

    while (fgets(dict->words[dict->count], sizeof(dict->words[dict->count]), file)) {
        trimNewline(dict->words[dict->count]);
        dict->count++;
        if (dict->count >= DICTIONARY_SIZE) {
            break;
        }
    }

    fclose(file);
}

int checkSpelling(Dictionary *dict, char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcmp(dict->words[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

void toLowerCase(char *str) {
    for (char *p = str; *p != '\0'; p++) {
        if (*p >= 'A' && *p <= 'Z') {
            *p += 32; // convert to lowercase
        }
    }
}

void suggestCorrections(Dictionary *dict, char *word) {
    printf("Did you mean:\n");
    for (int i = 0; i < dict->count; i++) {
        char *dictWord = dict->words[i];
        // Simple suggestion logic: check if the length is similar
        if (strlen(dictWord) >= strlen(word) - 1 && strlen(dictWord) <= strlen(word) + 1) {
            printf("- %s\n", dictWord);
        }
    }
}

void trimNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}