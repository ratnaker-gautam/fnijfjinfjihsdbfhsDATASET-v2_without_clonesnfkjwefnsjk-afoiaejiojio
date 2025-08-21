//Falcon-180B DATASET v1.0 Category: Text processing ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_WORD_COUNT 1000
#define MAX_LINE_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *word1 = (WordCount *)a;
    WordCount *word2 = (WordCount *)b;
    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORD_COUNT];
    int numWords = 0;
    int numLines = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        numLines++;

        // Tokenize the line into words
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            strcpy(word, token);

            // Check if the word is already in the wordCounts array
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (i == numWords) {
                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    // Sort the wordCounts array by word
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print the results
    printf("Number of lines: %d\n", numLines);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}