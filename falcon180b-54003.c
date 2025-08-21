//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, inputFile)!= NULL) {
        char* word = strtok(line, " \t\n\r\f\v,.!?;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    break;
                }
            }
            WordCount* wordCount = malloc(sizeof(WordCount));
            strcpy(wordCount->word, word);
            wordCount->count = 1;
            int j;
            for (j = 0; j < i; j++) {
                word[j] = tolower(word[j]);
            }
            word = strtok(NULL, " \t\n\r\f\v,.!?;:");
        }
    }

    fclose(inputFile);

    WordCount* wordCounts = malloc(sizeof(WordCount) * MAX_WORDS);
    int numWords = 0;

    FILE* outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        return 1;
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    fprintf(outputFile, "Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        fprintf(outputFile, "%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    fclose(outputFile);

    return 0;
}