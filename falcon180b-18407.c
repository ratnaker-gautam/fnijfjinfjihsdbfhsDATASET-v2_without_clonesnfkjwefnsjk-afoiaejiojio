//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordCounts(WordCount *wordCounts, int count) {
    qsort(wordCounts, count, sizeof(WordCount), compareWords);

    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LEN];
    WordCount wordCounts[MAX_WORD_COUNT];
    int wordCount = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int len = strlen(line);

        for (int i = 0; i < len; i++) {
            if (isalpha(line[i])) {
                int j = 0;

                while (isalpha(line[i])) {
                    word[j++] = tolower(line[i++]);
                }

                word[j] = '\0';

                for (int k = 0; k < wordCount; k++) {
                    if (strcmp(word, wordCounts[k].word) == 0) {
                        wordCounts[k].count++;
                        break;
                    }
                }

                if (wordCount >= MAX_WORD_COUNT) {
                    printf("Maximum word count reached.\n");
                    break;
                }

                strcpy(wordCounts[wordCount].word, word);
                wordCounts[wordCount].count = 1;
                wordCount++;
            }
        }
    }

    fclose(file);

    printWordCounts(wordCounts, wordCount);

    return 0;
}