//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1000];
    char *word;
    WordCount *wordCounts = NULL;
    int numWords = 0;
    int i, j;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(2);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), fp)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Count the number of words in the line
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            numWords++;

            // Check if we need to allocate more memory for wordCounts
            if (numWords > MAX_WORDS) {
                WordCount *newWordCounts = realloc(wordCounts, sizeof(WordCount) * (numWords + 100));
                if (newWordCounts == NULL) {
                    printf("Error allocating memory\n");
                    exit(3);
                }
                wordCounts = newWordCounts;
            }

            // Check if the word is already in the wordCounts array
            for (j = 0; j < numWords; j++) {
                if (strcmp(word, wordCounts[j].word) == 0) {
                    wordCounts[j].count++;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (j == numWords) {
                strncpy(wordCounts[numWords - 1].word, word, MAX_WORD_LENGTH);
                wordCounts[numWords - 1].count = 1;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    // Print the word counts
    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    // Free memory
    free(wordCounts);

    return 0;
}