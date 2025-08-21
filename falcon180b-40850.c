//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define WORD_SIZE 50

typedef struct {
    char word[WORD_SIZE];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void readWords(FILE *file, Word *words) {
    char line[256];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) > 0 && word[0]!= '\n' && word[0]!= '\r') {
                int i;
                for (i = 0; i < strlen(word); i++) {
                    word[i] = tolower(word[i]);
                }
                word[strcspn(word, "0123456789")] = '\0';
                Word *match = bsearch(word, words, MAX_WORDS, sizeof(Word), compareWords);
                if (match == NULL) {
                    if (strlen(word) < WORD_SIZE) {
                        strcpy(match->word, word);
                        match->count = 1;
                    } else {
                        printf("Error: Word '%s' is too long.\n", word);
                    }
                } else {
                    match->count++;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void writeWords(FILE *file, Word *words) {
    qsort(words, MAX_WORDS, sizeof(Word), compareWords);
    fprintf(file, "Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            fprintf(file, "%s\t%d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char **argv) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }
    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 2;
    }
    Word words[MAX_WORDS];
    readWords(input_file, words);
    fclose(input_file);
    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        return 3;
    }
    writeWords(output_file, words);
    fclose(output_file);
    return 0;
}