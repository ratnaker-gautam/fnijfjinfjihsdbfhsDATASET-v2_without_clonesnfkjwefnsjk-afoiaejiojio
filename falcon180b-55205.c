//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i = 0;
    int j = 0;
    int k = 0;

    inputFile = fopen("movie_reviews.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                word[j++] = tolower(line[i]);
            } else {
                if (j > 0) {
                    word[j] = '\0';
                    for (k = 0; k < numWords; k++) {
                        if (strcmp(words[k].word, word) == 0) {
                            words[k].count++;
                            break;
                        }
                    }
                    if (k == numWords) {
                        strcpy(words[numWords].word, word);
                        words[numWords].count = 1;
                        numWords++;
                    }
                    j = 0;
                }
            }
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Top 10 Most Frequent Words:\n");
    for (i = 0; i < 10 && i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}