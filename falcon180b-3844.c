//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000
#define MAX_LINE_LENGTH 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initWordCount(WordCount *wordCount) {
    strcpy(wordCount->word, "");
    wordCount->count = 0;
}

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

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORD_COUNT];
    int wordCount = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *wordStart = line;
        while (*wordStart!= '\0') {
            if (isalpha(*wordStart)) {
                if (wordCount >= MAX_WORD_COUNT) {
                    printf("Error: too many unique words\n");
                    fclose(file);
                    return 1;
                }
                WordCount *word = &wordCounts[wordCount];
                initWordCount(word);
                while (isalpha(*wordStart)) {
                    strncat(word->word, wordStart, 1);
                    wordStart++;
                }
                wordCount++;
            } else {
                wordStart++;
            }
        }
    }

    fclose(file);
    printWordCounts(wordCounts, wordCount);

    return 0;
}