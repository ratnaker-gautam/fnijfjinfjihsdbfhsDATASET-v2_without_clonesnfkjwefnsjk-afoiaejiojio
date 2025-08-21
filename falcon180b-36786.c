//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define SPAM_THRESHOLD 0.5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    char *word;
    int numWords = 0;
    WordCount *wordCounts = malloc(MAX_WORDS * sizeof(WordCount));

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Too many words in file.\n");
                exit(1);
            }

            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    int numSpamWords = 0;
    float spamPercentage = 0.0;

    for (int i = 0; i < numWords; i++) {
        if (wordCounts[i].count > SPAM_THRESHOLD * numWords) {
            numSpamWords++;
        }
    }

    spamPercentage = (float)numSpamWords / numWords * 100.0;

    printf("Number of spam words: %d\n", numSpamWords);
    printf("Spam percentage: %.2f%%\n", spamPercentage);

    free(wordCounts);
    return 0;
}