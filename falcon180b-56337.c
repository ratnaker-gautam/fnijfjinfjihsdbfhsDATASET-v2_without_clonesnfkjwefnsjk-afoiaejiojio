//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define SPAM_THRESHOLD 3

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *inputFile;
    char line[1024];
    char word[MAX_WORD_LEN];
    WordCount words[1000];
    int numWords = 0;
    int spamCount = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (numWords >= 1000) {
                printf("Error: Too many words in input file.\n");
                exit(1);
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        if (words[i].count >= SPAM_THRESHOLD) {
            printf("%s: %d\n", words[i].word, words[i].count);
            spamCount++;
        }
    }

    if (spamCount == 0) {
        printf("No spam detected.\n");
    } else {
        printf("%d spam words detected.\n", spamCount);
    }

    return 0;
}