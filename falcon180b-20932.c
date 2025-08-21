//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *) a;
    WordCount *wc2 = (WordCount *) b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s.\n", argv[1]);
        return 1;
    }

    char line[1024];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    int totalWords = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        totalWords += countWords(line, word);
    }

    WordCount *wordArray = malloc(sizeof(WordCount) * totalWords);
    if (wordArray == NULL) {
        printf("Error: Could not allocate memory.\n");
        return 1;
    }

    rewind(fp);
    while (fgets(line, sizeof(line), fp)!= NULL) {
        countWords(line, word);
        strcpy(wordArray[wordCount].word, word);
        wordArray[wordCount].count = 1;
        wordCount++;
    }

    qsort(wordArray, totalWords, sizeof(WordCount), compareWords);

    printf("Total words: %d\n", totalWords);
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
    }

    free(wordArray);
    fclose(fp);
    return 0;
}

int countWords(char *line, char *word) {
    int wordCount = 0;
    char *p = line;
    while (*p!= '\0') {
        if (isalpha(*p)) {
            strcpy(word, "");
            while (isalpha(*p)) {
                strcat(word, tolower(tolower(*p)));
                p++;
            }
            wordCount++;
        }
        p++;
    }
    return wordCount;
}