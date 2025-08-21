//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void addWord(WordCount *wordCounts, int numWords, char *word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    WordCount newWordCount;
    newWordCount.word = strdup(word);
    newWordCount.count = 1;
    wordCounts = realloc(wordCounts, sizeof(WordCount) * (numWords + 1));
    memmove(wordCounts + 1, wordCounts, sizeof(WordCount) * numWords);
    wordCounts[0] = newWordCount;
}

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_LINE_LENGTH];
    int numWords = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s file\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            strncpy(word, token, MAX_WORD_LENGTH);
            word[MAX_WORD_LENGTH - 1] = '\0';
            addWord(wordCounts, numWords, word);
            token = strtok(NULL, " \t\n\r\f\v");
        }
        numWords = 0;
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}