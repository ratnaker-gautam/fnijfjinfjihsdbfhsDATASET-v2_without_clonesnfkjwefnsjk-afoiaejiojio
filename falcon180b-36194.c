//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int count;
} WordCount;

int main() {
    FILE *inputFile, *outputFile;
    char ch;
    int i, j, k, numWords = 0;
    WordCount words[MAX_WORDS];

    srand(time(NULL));
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    while ((ch = fgetc(inputFile))!= EOF) {
        if (isalpha(ch)) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                exit(1);
            }
            for (j = 0; j < MAX_WORD_LEN; j++) {
                if (isalpha(ch)) {
                    words[numWords].word[j] = tolower(ch);
                    j++;
                } else {
                    words[numWords].word[j] = '\0';
                    break;
                }
            }
            numWords++;
        }
    }

    fclose(inputFile);

    for (i = 0; i < numWords; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].count += words[j].count;
                words[j].count = 0;
            }
        }
    }

    outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }

    for (i = 0; i < numWords; i++) {
        if (words[i].count > 0) {
            fprintf(outputFile, "%s: %d\n", words[i].word, words[i].count);
        }
    }

    fclose(outputFile);

    return 0;
}