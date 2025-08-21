//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[20];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return wordB->frequency - wordA->frequency;
}

int isSpam(char *message, int messageLength) {
    char *word = strtok(message, " ");
    WordFrequency words[MAX_WORDS] = {0};
    int numWords = 0;

    while (word!= NULL && numWords < MAX_WORDS) {
        if (strlen(word) >= MIN_WORD_LENGTH) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].frequency = 1;
                numWords++;
            }
        }
        word = strtok(NULL, " ");
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    int totalFrequency = 0;
    int spamFrequency = 0;

    for (int i = 0; i < numWords; i++) {
        totalFrequency += words[i].frequency;
        if (strcmp(words[i].word, "viagra") == 0 || strcmp(words[i].word, "cialis") == 0) {
            spamFrequency += words[i].frequency;
        }
    }

    if (spamFrequency > totalFrequency / 2) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char message[1000] = "Buy viagra and cialis online now! Limited time offer!";
    int messageLength = strlen(message);

    if (isSpam(message, messageLength)) {
        printf("Spam detected!\n");
    } else {
        printf("Not spam.\n");
    }

    return 0;
}