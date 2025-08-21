//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50
#define MIN_WORD_LEN 3

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        exit(1);
    }

    char line[MAX_WORD_LEN];
    char *word = NULL;
    int numWords = 0;
    WordCount *wordCounts = NULL;
    int numWordCounts = 0;

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        word = strtok(line, " \t\n\r\f\v,.!?;:\"'()[]{}<>");
        while (word!= NULL) {
            int wordLen = strlen(word);
            if (wordLen >= MIN_WORD_LEN) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: maximum number of words (%d) reached\n", MAX_WORDS);
                    exit(1);
                }
                if (numWordCounts >= MAX_WORDS) {
                    printf("Error: maximum number of word counts (%d) reached\n", MAX_WORDS);
                    exit(1);
                }
                strcpy(wordCounts[numWordCounts].word, word);
                wordCounts[numWordCounts].count = 1;
                numWordCounts++;
            }
            numWords++;
            word = strtok(NULL, " \t\n\r\f\v,.!?;:\"'()[]{}<>");
        }
    }

    fclose(file);

    qsort(wordCounts, numWordCounts, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}