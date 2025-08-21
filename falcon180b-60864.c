//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void initWordCount(WordCount *wc) {
    wc->count = 0;
    strcpy(wc->word, "");
}

void updateWordCount(WordCount *wc, char *word) {
    int len = strlen(word);
    if (len > MAX_WORD_LEN) {
        len = MAX_WORD_LEN;
    }
    strncpy(wc->word, word, len);
    wc->count++;
}

void printWordCounts(WordCount *counts, int n) {
    printf("Word counts:\n");
    for (int i = 0; i < n; i++) {
        printf("%s: %d\n", counts[i].word, counts[i].count);
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    int n = 10; // Number of top words to display
    WordCount counts[n];
    for (int i = 0; i < n; i++) {
        initWordCount(&counts[i]);
    }

    fp = fopen("ebook.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        int len = strlen(line);
        char *p = line;
        while ((p = strtok(p, " \t\n\r\f\v.,?!;:\"'"))!= NULL) {
            int wordLen = strlen(p);
            if (wordLen > MAX_WORD_LEN) {
                wordLen = MAX_WORD_LEN;
            }
            strcpy(word, p);
            for (int j = 0; j < wordLen; j++) {
                if (!isalpha(word[j])) {
                    word[j] = '\0';
                    wordLen = j;
                    break;
                }
            }
            updateWordCount(&counts[0], word);
        }
    }

    fclose(fp);

    printWordCounts(counts, n);

    return 0;
}