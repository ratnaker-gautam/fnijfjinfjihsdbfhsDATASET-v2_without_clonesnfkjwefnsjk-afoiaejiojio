//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

void printTopWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Top %d words:\n", numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordCount wordCounts[MAX_WORD_COUNT];

    // Open the log file
    file = fopen("logfile.txt", "r");
    if (file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    // Read the log file
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " \t\r\n\f\v");
        while (token!= NULL) {
            // Convert the word to lowercase
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Increment the word count
            int index = 0;
            while (index < wordCount) {
                if (strcmp(word, wordCounts[index].word) == 0) {
                    wordCounts[index].count++;
                    break;
                }
                index++;
            }
            if (index == wordCount) {
                // Add the new word to the word count array
                strcpy(wordCounts[wordCount].word, word);
                wordCounts[wordCount].count = 1;
                wordCount++;
            }

            token = strtok(NULL, " \t\r\n\f\v");
        }
    }

    // Close the log file
    fclose(file);

    // Print the top words
    printTopWords(wordCounts, wordCount);

    return 0;
}