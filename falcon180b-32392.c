//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 100000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *) a;
    WordCount *wc2 = (WordCount *) b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *fp;
    char line[MAX_LOG_SIZE];
    char *token;
    WordCount wc[MAX_LOG_SIZE];
    int numWords = 0;

    if ((fp = fopen("logfile.txt", "r")) == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    while (fgets(line, MAX_LOG_SIZE, fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (numWords >= MAX_LOG_SIZE) {
                printf("Log file too large!\n");
                exit(1);
            }

            strcpy(wc[numWords].word, token);
            wc[numWords].count = 1;
            numWords++;

            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    qsort(wc, numWords, sizeof(WordCount), compareWords);

    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wc[i].word, wc[i].count);
    }

    return 0;
}