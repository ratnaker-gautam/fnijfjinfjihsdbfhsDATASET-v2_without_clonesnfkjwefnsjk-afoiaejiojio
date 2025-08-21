//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* w1 = a;
    const WordCount* w2 = b;
    return strcmp(w1->word, w2->word);
}

int main() {
    FILE* logFile = fopen("logfile.txt", "r");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    char line[1024];
    char* word;
    WordCount wordCounts[100000];
    int numWords = 0;

    while (fgets(line, sizeof(line), logFile)!= NULL) {
        word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            if (numWords >= 100000) {
                printf("Too many words in log file.\n");
                fclose(logFile);
                return 1;
            }

            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                printf("Word too long: %s\n", word);
                fclose(logFile);
                return 1;
            }

            strcpy(wordCounts[numWords].word, word);
            wordCounts[numWords].count = 1;
            numWords++;

            word = strtok(NULL, " \t\r\n");
        }
    }

    fclose(logFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}