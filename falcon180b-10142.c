//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

void printTopWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Top %d words:\n", numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int isSpam(const char *emailContent) {
    const char *spamWords[] = {"viagra", "cialis", "free", "money", "earn", "income", "work from home", "guaranteed", "investment", "opportunity"};
    int numSpamWords = sizeof(spamWords) / sizeof(spamWords[0]);

    WordCount wordCounts[MAX_WORDS];
    memset(wordCounts, 0, sizeof(wordCounts));

    char *token = strtok(emailContent, " ");
    while (token!= NULL) {
        int wordLen = strlen(token);
        if (wordLen > 0 && wordLen <= MAX_WORD_LEN) {
            for (int i = 0; i < numSpamWords; i++) {
                if (strcmp(token, spamWords[i]) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
        }

        token = strtok(NULL, " ");
    }

    int totalSpamWords = 0;
    for (int i = 0; i < numSpamWords; i++) {
        totalSpamWords += wordCounts[i].count;
    }

    return totalSpamWords >= 3;
}

int main() {
    char emailContent[1000];

    printf("Enter email content: ");
    fgets(emailContent, sizeof(emailContent), stdin);

    if (isSpam(emailContent)) {
        printf("Email is spam!\n");
    } else {
        printf("Email is not spam.\n");
    }

    return 0;
}