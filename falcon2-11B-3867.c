//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char word[MAX_LENGTH];
    int frequency;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *wordA = *(const Word **)a;
    const Word *wordB = *(const Word **)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char text[MAX_LENGTH];
    printf("Enter a string of text: ");
    fgets(text, MAX_LENGTH, stdin);

    int numWords = 0;
    int positiveCount = 0;
    int negativeCount = 0;

    Word words[MAX_LENGTH];
    for (int i = 0; i < MAX_LENGTH; i++) {
        words[i].frequency = 0;
        words[i].word[0] = '\0';
    }

    char *token = strtok(text, " ");
    while (token!= NULL) {
        if (strlen(token) == 0) {
            continue;
        }

        for (int i = 0; i < MAX_LENGTH; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].frequency++;
                break;
            }
        }

        numWords++;

        if (strcmp(token, "positive") == 0) {
            positiveCount++;
        } else if (strcmp(token, "negative") == 0) {
            negativeCount++;
        }

        token = strtok(NULL, " ");
    }

    qsort(words, numWords, sizeof(Word), compareWords);

    printf("Positive count: %d\n", positiveCount);
    printf("Negative count: %d\n", negativeCount);
    printf("Total word count: %d\n", numWords);

    for (int i = 0; i < numWords; i++) {
        if (words[i].frequency > 0) {
            printf("%d %s\n", words[i].frequency, words[i].word);
        }
    }

    int sentiment = 0;
    if (positiveCount > negativeCount) {
        sentiment = 1;
    } else if (negativeCount > positiveCount) {
        sentiment = -1;
    } else {
        sentiment = 0;
    }

    printf("Sentiment: %d\n", sentiment);

    return 0;
}