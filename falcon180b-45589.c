//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_WORD_LENGTH 50
#define MAX_NUM_THREADS 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void *countWords(void *arg) {
    char *line = (char *) arg;
    char *word = strtok(line, " ");
    WordCount *wordCounts = (WordCount *) malloc(MAX_LOG_SIZE * sizeof(WordCount));
    int numWords = 0;

    while (word!= NULL) {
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
        word = strtok(NULL, " ");
    }

    pthread_exit(0);
}

int main() {
    FILE *fp;
    char line[MAX_LOG_SIZE];
    char *token = NULL;
    int numThreads = 0;
    pthread_t threads[MAX_NUM_THREADS];

    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LOG_SIZE, fp)!= NULL) {
        token = strtok(line, "\n");
        pthread_create(&threads[numThreads], NULL, countWords, (void *) token);
        numThreads++;
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(fp);
    return 0;
}