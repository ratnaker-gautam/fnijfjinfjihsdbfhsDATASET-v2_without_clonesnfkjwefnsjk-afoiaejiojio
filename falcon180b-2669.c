//Falcon-180B DATASET v1.0 Category: File handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void readWords(FILE *file, Word words[]) {
    char line[MAX_WORD_LENGTH];
    char *token;
    int i = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.;?!-");

        while (token!= NULL) {
            int j;
            for (j = 0; j < strlen(token); j++) {
                if (!isalpha(token[j])) {
                    token[j] = '\0';
                }
            }

            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;

            token = strtok(NULL, ",.;?!-");
        }
    }
}

void writeWords(FILE *file, Word words[]) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            fprintf(file, "%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *inputFile, *outputFile;
    Word words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    readWords(inputFile, words);

    outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }

    writeWords(outputFile, words);

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}