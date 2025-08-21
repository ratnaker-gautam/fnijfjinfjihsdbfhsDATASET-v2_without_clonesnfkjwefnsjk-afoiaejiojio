//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 10000

typedef struct {
    char *word;
    int count;
} WordCount;

void addWord(char *word, int count, WordCount **wordCounts, int *numWords) {
    WordCount *newWordCounts = realloc(*wordCounts, (*numWords + 1) * sizeof(WordCount));
    if (newWordCounts == NULL) {
        printf("Error: Out of memory.\n");
        exit(1);
    }
    *wordCounts = newWordCounts;
    newWordCounts[*numWords].word = strdup(word);
    newWordCounts[*numWords].count = count;
    (*numWords)++;
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_CHAR];
    char *word;
    int numWords = 0;
    WordCount *wordCounts = NULL;

    file = fopen("movie_reviews.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_CHAR, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (isalpha(word[0])) {
                addWord(word, 1, &wordCounts, &numWords);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    printWordCounts(wordCounts, numWords);

    free(wordCounts);
    fclose(file);

    return 0;
}