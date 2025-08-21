//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = a;
    const WordCount* wordB = b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* file = fopen("logfile.txt", "r");
    if (file == NULL) {
        printf("Error opening logfile.txt\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int lineCount = 0;
    int totalWordCount = 0;
    WordCount words[MAX_WORD_COUNT];
    int numWords = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        lineCount++;

        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        char* word = strtok(line, " ");
        while (word!= NULL) {
            if (numWords == MAX_WORD_COUNT) {
                printf("Error: Too many words in logfile.txt\n");
                return 1;
            }

            strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
            words[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
            words[numWords].count = 1;

            numWords++;

            word = strtok(NULL, " ");
        }

        totalWordCount += numWords;
    }

    fclose(file);

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word frequency table
    printf("Word frequency table:\n");
    printf("---------------------\n");
    printf("Line count: %d\n", lineCount);
    printf("Total word count: %d\n", totalWordCount);
    printf("---------------------\n");

    for (int i = 0; i < numWords; i++) {
        printf("%-64s %d\n", words[i].word, words[i].count);
    }

    return 0;
}