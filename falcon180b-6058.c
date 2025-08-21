//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_NUM_WORDS];
    int numWords = 0;
    int wordLength;

    // Open the file for reading
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read each line of the file
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }
        // Tokenize the line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Check if the word is already in the wordCounts array
            int j;
            for (j = 0; j < numWords; j++) {
                if (strcmp(wordCounts[j].word, token) == 0) {
                    // If the word is already in the array, increment its count
                    wordCounts[j].count++;
                    break;
                }
            }
            // If the word is not in the array, add it with a count of 1
            if (j == numWords) {
                strcpy(wordCounts[numWords].word, token);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            // Get the next token
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close the file
    fclose(file);

    // Print the word counts
    printWordCounts(wordCounts, numWords);

    return 0;
}