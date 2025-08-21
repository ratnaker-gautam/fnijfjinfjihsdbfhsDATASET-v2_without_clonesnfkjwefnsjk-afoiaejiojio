//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    char text[1000000];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordCount words[MAX_WORDS];
    int i, j;

    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        fclose(inputFile);
        return 1;
    }

    while (fgets(text, sizeof(text), inputFile)!= NULL) {
        char *p = strtok(text, " \t\n\r\f\v.,!?:;\"'()[]{}<>");
        while (p!= NULL) {
            strcpy(word, p);
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            for (i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == wordCount) {
                if (wordCount >= MAX_WORDS) {
                    printf("Maximum number of words (%d) reached.\n", MAX_WORDS);
                    break;
                }
                strcpy(words[wordCount].word, word);
                words[wordCount].count = 1;
                wordCount++;
            }
            p = strtok(NULL, " \t\n\r\f\v.,!?:;\"'()[]{}<>");
        }
    }

    fprintf(outputFile, "Word\tCount\n");
    for (i = 0; i < wordCount; i++) {
        fprintf(outputFile, "%s\t%d\n", words[i].word, words[i].count);
    }

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}