//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int wordFrequencyCompare(const void *a, const void *b) {
    return (*(struct WordFrequency*)b).frequency - (*(struct WordFrequency*)a).frequency;
}

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    char buffer[1024];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int wordCount = 0;
    struct WordFrequency wordFrequencies[MAX_WORDS];

    while (fgets(buffer, sizeof(buffer), inputFile)!= NULL) {
        char *token = strtok(buffer, ",.?!;:");
        while (token!= NULL) {
            wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }
            strncpy(word, token, wordLength);
            word[wordLength] = '\0';

            struct WordFrequency *frequency = bsearch(word, wordFrequencies, wordCount, sizeof(struct WordFrequency), wordFrequencyCompare);
            if (frequency == NULL) {
                if (wordCount >= MAX_WORDS) {
                    printf("Too many unique words in input file.\n");
                    exit(1);
                }
                strcpy(frequency->word, word);
                frequency->frequency = 1;
                wordCount++;
            } else {
                frequency->frequency++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(wordFrequencies, wordCount, sizeof(struct WordFrequency), wordFrequencyCompare);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    fclose(inputFile);
    return 0;
}