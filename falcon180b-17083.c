//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

char *dictionary[MAX_WORDS];
int num_words = 0;

int is_word(char *word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void load_dictionary(char *filename) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char *word;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error loading dictionary file.\n");
        exit(1);
    }
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, " \t\n\r");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Dictionary is full.\n");
                exit(1);
            }
            dictionary[num_words++] = strdup(word);
            word = strtok(NULL, " \t\n\r");
        }
    }
    fclose(fp);
}

void spell_check(char *filename) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char *word;
    int i;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, " \t\n\r");
        while (word!= NULL) {
            if (!is_word(word)) {
                printf("Possible spelling mistake: %s\n", word);
            }
            word = strtok(NULL, " \t\n\r");
        }
    }
    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        exit(1);
    }
    load_dictionary(argv[1]);
    spell_check(argv[2]);
    return 0;
}