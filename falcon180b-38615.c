//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void load_dictionary(char *filename, struct word *dictionary, int *num_words) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    int i, j;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    *num_words = 0;
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (!isalpha(line[i])) {
                line[i] = '\0';
            }
        }
        strcpy(dictionary[*num_words].word, toupper(line));
        dictionary[*num_words].count = 1;
        (*num_words)++;
    }

    fclose(fp);
}

void spell_check(char *filename, struct word *dictionary, int num_words) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    int i, j, k;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (!isalpha(line[i])) {
                line[i] = '\0';
            }
        }
        for (j = 0; j < num_words; j++) {
            if (strcmp(dictionary[j].word, line) == 0) {
                printf("%s (line %d): %s\n", filename, i + 1, dictionary[j].word);
                return;
            }
        }
        for (k = 0; k < strlen(line); k++) {
            if (!isalpha(line[k])) {
                line[k] = '\0';
            }
        }
        if (strcmp(line, "")!= 0) {
            printf("%s (line %d): %s\n", filename, i + 1, line);
        }
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    char *filename;
    char *dictionary_filename;
    struct word dictionary[MAX_WORDS];
    int num_words;

    if (argc < 3) {
        printf("Usage: %s <filename> <dictionary_filename>\n", argv[0]);
        exit(1);
    }

    filename = argv[1];
    dictionary_filename = argv[2];

    load_dictionary(dictionary_filename, dictionary, &num_words);
    spell_check(filename, dictionary, num_words);

    return 0;
}