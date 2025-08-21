//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_DICTIONARY_SIZE 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_word;
} DictionaryEntry;

DictionaryEntry dictionary[MAX_DICTIONARY_SIZE];
int num_entries;

void add_word(char *word) {
    DictionaryEntry entry;
    strcpy(entry.word, word);
    entry.is_word = true;
    dictionary[num_entries] = entry;
    num_entries++;
}

void load_dictionary(char *filename) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    i = 0;
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        if (strlen(line) > 0) {
            add_word(line);
        }
    }

    fclose(file);
}

bool is_word(char *word) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(word, dictionary[i].word) == 0) {
            return true;
        }
    }

    return false;
}

void check_spelling(char *filename) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        i = 0;
        while ((j = strcspn(line, ",.?!;:\"'"))!= strlen(line)) {
            strncat(word, line, j);
            if (is_word(word)) {
                printf("%s\n", line);
            } else {
                printf("Possible spelling error: %s\n", line);
            }
            i = j + 1;
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        exit(1);
    }

    load_dictionary(argv[1]);
    check_spelling(argv[2]);

    return 0;
}