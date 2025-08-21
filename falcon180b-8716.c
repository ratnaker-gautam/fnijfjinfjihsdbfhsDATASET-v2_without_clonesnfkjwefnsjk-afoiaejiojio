//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_MESSAGE_LENGTH 5000
#define MAX_WORDS 1000
#define THRESHOLD 5 // Spam threshold, adjust as needed

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount counts[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        counts[i].count = 0;
    }
}

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int isSpam(char *message, WordCount counts[]) {
    int wordCount = 0;
    char *word = strtok(message, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, counts[i].word) == 0) {
                counts[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) { // New word
            strcpy(counts[wordCount].word, word);
            counts[wordCount].count = 1;
            wordCount++;
        }
        word = strtok(NULL, " ");
    }
    qsort(counts, MAX_WORDS, sizeof(WordCount), compareWords);
    int spamCount = 0;
    for (int i = 0; i < MAX_WORDS && spamCount < THRESHOLD; i++) {
        if (counts[i].count >= 5) {
            spamCount++;
        }
    }
    return spamCount >= THRESHOLD;
}

int main() {
    FILE *trainingFile = fopen("training_data.txt", "r");
    if (trainingFile == NULL) {
        printf("Error opening training data file.\n");
        return 1;
    }
    WordCount counts[MAX_WORDS];
    initializeWordCounts(counts);
    char message[MAX_MESSAGE_LENGTH];
    while (fgets(message, MAX_MESSAGE_LENGTH, trainingFile)!= NULL) {
        if (isSpam(message, counts)) {
            printf("Spam: %s\n", message);
        } else {
            printf("Not spam: %s\n", message);
        }
    }
    fclose(trainingFile);
    return 0;
}