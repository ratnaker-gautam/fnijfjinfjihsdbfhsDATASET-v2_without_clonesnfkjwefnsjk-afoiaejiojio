//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define THRESHOLD 5.0

typedef struct {
    char word[WORD_LENGTH];
    float score;
} Word;

float hammingDistance(char *str1, char *str2, int length) {
    int i;
    float sum = 0.0;
    for (i = 0; i < length; i++) {
        if (str1[i] != str2[i])
            sum += pow(2.0, (float)i) / pow(2.0, (float)length);
    }
    return sum;
}

void detectSpam(char *message, Word words[]) {
    int i, j, numWords = 0;
    float wordScore;

    while (message[0] != '\0') {
        i = 0;
        while (message[i] != ' ' && message[i] != '\0') {
            i++;
        }

        strncpy(words[numWords].word, message, i);
        words[numWords].word[i] = '\0';
        numWords++;

        message += i + 1;

        if (numWords >= MAX_WORDS) {
            printf("Warning: Maximum number of words reached\n");
            return;
        }
    }

    for (i = 0; i < numWords; i++) {
        for (j = i + 1; j < numWords; j++) {
            wordScore = hammingDistance(words[i].word, words[j].word, strlen(words[i].word));
            words[i].score += wordScore;
            words[j].score += wordScore;
        }
    }

    for (i = 0; i < numWords; i++) {
        if (words[i].score > THRESHOLD) {
            printf("Spam detected: %s\n", words[i].word);
        }
    }
}

int main() {
    Word words[MAX_WORDS];
    char message[1000];

    printf("Enter the spam message: ");
    fgets(message, sizeof(message), stdin);

    detectSpam(message, words);

    return 0;
}