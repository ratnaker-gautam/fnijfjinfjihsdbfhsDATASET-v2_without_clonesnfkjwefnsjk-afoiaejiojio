//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 100000
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *) a;
    WordCount *wordB = (WordCount *) b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    WordCount words[MAX_NUM_LINES];
    int numWords = 0;
    int numLines = 0;

    file = fopen("logfile.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        numLines++;

        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Tokenize line into words
        token = strtok(line, " ");
        while (token!= NULL) {
            // Check if we've reached the maximum number of words
            if (numWords == MAX_NUM_LINES) {
                printf("Warning: Reached maximum number of words.\n");
                break;
            }

            // Copy word into WordCount struct
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;

            numWords++;

            // Get next word
            token = strtok(NULL, " ");
        }
    }

    // Sort words alphabetically
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print results
    printf("Number of lines: %d\n", numLines);
    printf("Number of words: %d\n", numWords);
    printf("Words:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}