//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define MAX_LINE_LEN 500

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *) a;
    WordCount *wordB = (WordCount *) b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile, *outputFile;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    WordCount words[10000];
    int numWords = 0;
    int i, j;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        fclose(inputFile);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, inputFile)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strcpy(word, "");
                j = i;
                while (isalpha(line[j])) {
                    strcat(word, tolower(line[j]));
                    j++;
                }
                if (strlen(word) > 0) {
                    for (i = 0; i < numWords; i++) {
                        if (strcmp(words[i].word, word) == 0) {
                            words[i].count++;
                            break;
                        }
                    }
                    if (i == numWords) {
                        strcpy(words[numWords].word, word);
                        words[numWords].count = 1;
                        numWords++;
                    }
                }
            }
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    fprintf(outputFile, "Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        fprintf(outputFile, "%s\t%d\n", words[i].word, words[i].count);
    }

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}