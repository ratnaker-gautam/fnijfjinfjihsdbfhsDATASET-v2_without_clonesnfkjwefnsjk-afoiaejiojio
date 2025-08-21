//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORD_COUNT];
    int numWordCounts = 0;
    int i;

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *p = line;
        while ((word[0] = *p)!= '\0') {
            // Remove leading/trailing whitespace
            while (isspace(word[0])) {
                p++;
                word[0] = *p;
            }
            // Remove punctuation
            while (!isspace(word[0]) &&!isalpha(word[0])) {
                p++;
                word[0] = *p;
            }
            // Convert to lowercase
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            // Add word to counts array
            int j;
            for (j = 0; j < numWordCounts; j++) {
                if (strcmp(wordCounts[j].word, word) == 0) {
                    wordCounts[j].count++;
                    break;
                }
            }
            if (j == numWordCounts) {
                // Add new word to counts array
                if (numWordCounts >= MAX_WORD_COUNT) {
                    printf("Error: too many unique words.\n");
                    fclose(file);
                    return 1;
                }
                strcpy(wordCounts[numWordCounts].word, word);
                wordCounts[numWordCounts].count = 1;
                numWordCounts++;
            }
        }
    }

    // Sort words by frequency
    qsort(wordCounts, numWordCounts, sizeof(WordCount), compareWords);

    // Print word frequency counts
    for (i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    // Close file
    fclose(file);
    return 0;
}