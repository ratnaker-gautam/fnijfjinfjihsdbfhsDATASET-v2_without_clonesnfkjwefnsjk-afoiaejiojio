//Falcon-180B DATASET v1.0 Category: File handling ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile, *outputFile;
    char line[MAX_LINE_SIZE];
    WordCount words[1000];
    int numWords = 0;

    if (argc < 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        fprintf(stderr, "Error opening input file: %s\n", argv[1]);
        exit(2);
    }

    outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        fprintf(stderr, "Error opening output file: %s\n", argv[2]);
        fclose(inputFile);
        exit(3);
    }

    while (fgets(line, MAX_LINE_SIZE, inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= 1000) {
                    fprintf(stderr, "Error: too many unique words\n");
                    fclose(inputFile);
                    fclose(outputFile);
                    exit(4);
                }
                strncpy(words[numWords].word, token, MAX_WORD_SIZE);
                words[numWords].word[MAX_WORD_SIZE - 1] = '\0';
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);
    fclose(outputFile);

    outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        fprintf(stderr, "Error opening output file: %s\n", argv[2]);
        exit(5);
    }

    fprintf(outputFile, "Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        fprintf(outputFile, "%s\t%d\n", words[i].word, words[i].count);
    }

    fclose(outputFile);

    return 0;
}