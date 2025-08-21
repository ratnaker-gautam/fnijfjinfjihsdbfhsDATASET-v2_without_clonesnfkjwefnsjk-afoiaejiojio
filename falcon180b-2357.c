//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCount(WordCount *wordCount) {
    memset(wordCount, 0, sizeof(WordCount));
}

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWordCount(WordCount *wordCount) {
    qsort(wordCount, MAX_WORDS, sizeof(WordCount), compareWords);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCount[i].count > 0) {
            printf("%s: %d\n", wordCount[i].word, wordCount[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordCount wordCount[MAX_WORDS];

    initializeWordCount(wordCount);

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                int wordIndex = 0;
                for (int i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(wordCount[i].word, token) == 0) {
                        wordIndex = i;
                        break;
                    }
                }

                if (wordIndex == MAX_WORDS) {
                    if (wordCount[MAX_WORDS - 1].count == 0) {
                        strcpy(wordCount[MAX_WORDS - 1].word, token);
                    }
                } else {
                    wordCount[wordIndex].count++;
                }
            }
            token = strtok(NULL, " ");
        }
    }

    printWordCount(wordCount);

    fclose(file);

    return 0;
}