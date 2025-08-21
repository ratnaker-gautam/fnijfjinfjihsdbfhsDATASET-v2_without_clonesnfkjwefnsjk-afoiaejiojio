//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

void readFile(FILE *file, char *filename, WordFrequency words[MAX_WORDS]) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            if (i >= MAX_WORDS) {
                printf("Error: Too many unique words in file.\n");
                exit(1);
            }
            words[i].word[0] = tolower(ch);
            int j = 1;
            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                if (j >= MAX_WORD_LEN) {
                    printf("Error: Word is too long.\n");
                    exit(1);
                }
                words[i].word[j++] = tolower(ch);
            }
            words[i].word[j] = '\0';
            words[i].count = 1;
            i++;
        }
    }
    fclose(file);
}

void printWords(WordFrequency words[MAX_WORDS], int numWords) {
    printf("Unique words found in file:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    WordFrequency words[MAX_WORDS];
    readFile(inputFile, argv[1], words);

    FILE *outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    int numWords = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            fprintf(outputFile, "%s %d\n", words[i].word, words[i].count);
            numWords++;
        }
    }

    fclose(inputFile);
    fclose(outputFile);

    printf("Total unique words: %d\n", numWords);

    return 0;
}