//Falcon-180B DATASET v1.0 Category: File handling ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000  // Maximum line size
#define MAX_WORD_SIZE 50    // Maximum word size
#define NUM_WORDS_IN_LINE 10 // Number of words in a line

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char *word;
    char *token;
    WordCount words[NUM_WORDS_IN_LINE];
    int numWords = 0;

    // Open the file
    file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        // Count the number of words in the line
        numWords = 0;
        token = strtok(line, " \t\n\r\f\v.?!;:");
        while (token!= NULL && numWords < NUM_WORDS_IN_LINE) {
            word = strdup(token);
            numWords++;
            token = strtok(NULL, " \t\n\r\f\v.?!;:");
        }

        // Sort the words in alphabetical order
        qsort(words, numWords, sizeof(WordCount), compareWords);

        // Print the sorted words with their counts
        for (int i = 0; i < numWords; i++) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }

        // Free the memory allocated for the words
        for (int i = 0; i < numWords; i++) {
            free(words[i].word);
        }
    }

    // Close the file
    fclose(file);

    return 0;
}