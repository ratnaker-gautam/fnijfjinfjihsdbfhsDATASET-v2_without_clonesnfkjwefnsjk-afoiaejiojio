//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency*)a;
    WordFrequency *wordB = (WordFrequency*)b;

    if(wordA->frequency > wordB->frequency)
        return -1;
    else if(wordA->frequency < wordB->frequency)
        return 1;
    else
        return 0;
}

int main() {
    FILE *inputFile;
    char line[100];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if(inputFile == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while(fgets(line, 100, inputFile)!= NULL) {
        int i = 0;
        while(line[i]!= '\0') {
            if(isalpha(line[i])) {
                strncpy(word, &line[i], MAX_WORD_LENGTH);
                word[strcspn(word, " \t\r\n")] = '\0';

                for(int j = 0; j < numWords; j++) {
                    if(strcmp(wordFrequencies[j].word, word) == 0) {
                        wordFrequencies[j].frequency++;
                        break;
                    }
                }

                if(numWords >= MAX_WORDS) {
                    printf("Error: maximum number of words reached.\n");
                    exit(1);
                }

                strcpy(wordFrequencies[numWords].word, word);
                wordFrequencies[numWords].frequency = 1;
                numWords++;
            }

            i++;
        }
    }

    fclose(inputFile);

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for(int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    return 0;
}