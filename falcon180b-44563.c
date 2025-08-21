//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORD_SIZE 100

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    FILE *logFile;
    char logLine[MAX_LOG_SIZE];
    WordCount *wordCounts = NULL;
    int numWords = 0;
    int numUniqueWords = 0;
    int i;

    // Open the log file
    logFile = fopen("logfile.txt", "r");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    // Read the log file and count the occurrences of each word
    while (fgets(logLine, MAX_LOG_SIZE, logFile)!= NULL) {
        char *token = strtok(logLine, " \t\n\r\f\v");
        while (token!= NULL) {
            if (numWords >= MAX_WORD_SIZE) {
                printf("Error: too many words in log file.\n");
                fclose(logFile);
                return 1;
            }
            strcpy(wordCounts[numWords].word, token);
            wordCounts[numWords].count = 0;
            numWords++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }
    fclose(logFile);

    // Count the occurrences of each word
    for (i = 0; i < numWords; i++) {
        char *word = wordCounts[i].word;
        int wordLen = strlen(word);
        char *logLineCopy = strdup(logLine);
        char *token = strtok(logLineCopy, " \t\n\r\f\v");
        while (token!= NULL) {
            if (strncmp(token, word, wordLen) == 0 && token[wordLen] == '\0') {
                wordCounts[i].count++;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
        free(logLineCopy);
    }

    // Sort the words by count
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print the results
    printf("Number of unique words: %d\n", numUniqueWords);
    printf("Number of total words: %d\n", numWords);
    printf("Number of words with zero occurrences: %d\n", numWords - numUniqueWords);
    printf("Top 10 most frequent words:\n");
    for (i = 0; i < 10 && i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}