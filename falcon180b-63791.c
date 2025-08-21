//Falcon-180B DATASET v1.0 Category: File handling ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char *line, WordCount *wordCounts, int numWords) {
    char *word = strtok(line, ",.?!;:");

    while (word!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }

        if (i == numWords) {
            WordCount *newWord = (WordCount *)malloc(sizeof(WordCount));
            newWord->word = strdup(word);
            newWord->count = 1;

            wordCounts = (WordCount *)realloc(wordCounts, sizeof(WordCount) * (numWords + 1));
            wordCounts[numWords] = *newWord;
            numWords++;
        }

        word = strtok(NULL, ",.?!;:");
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[1024];
    WordCount wordCounts[100];
    int numWords = 0;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        countWords(line, wordCounts, numWords);
    }

    fclose(file);

    printWordCounts(wordCounts, numWords);

    return 0;
}