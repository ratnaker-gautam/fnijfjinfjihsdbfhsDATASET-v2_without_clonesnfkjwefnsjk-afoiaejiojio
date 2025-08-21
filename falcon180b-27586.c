//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    FILE *logFile = fopen(argv[1], "r");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    WordCount wordCounts[MAX_LINE_LENGTH];
    int numWords = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, logFile)!= NULL) {
        char *token = strtok(line, " \t\n");
        while (token!= NULL) {
            int tokenLength = strlen(token);
            if (tokenLength > MAX_WORD_LENGTH) {
                tokenLength = MAX_WORD_LENGTH;
            }
            WordCount *wc = &wordCounts[numWords];
            strncpy(wc->word, token, tokenLength);
            wc->word[tokenLength] = '\0';
            wc->count++;
            numWords++;
            if (numWords == MAX_LINE_LENGTH) {
                printf("Error: too many unique words in log file.\n");
                fclose(logFile);
                return 1;
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(logFile);

    printWordCounts(wordCounts, numWords);

    return 0;
}