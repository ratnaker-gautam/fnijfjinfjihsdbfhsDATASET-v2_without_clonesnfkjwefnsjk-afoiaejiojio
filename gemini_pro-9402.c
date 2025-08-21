//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char* word;
    int count;
} WordCount;

int compareWordCounts(const void* a, const void* b) {
    const WordCount* wc1 = (const WordCount*)a;
    const WordCount* wc2 = (const WordCount*)b;
    return wc2->count - wc1->count;
}

int main() {
    char* message = "This is a spam message. It contains a lot of repeated words like spam, viagra, and casino.";

    // Tokenize the message into words
    char* words[MAX_WORDS];
    int numWords = 0;
    char* token = strtok(message, " ");
    while (token != NULL) {
        words[numWords++] = token;
        token = strtok(NULL, " ");
    }

    // Count the occurrences of each word
    WordCount wordCounts[MAX_WORDS];
    int numWordCounts = 0;
    for (int i = 0; i < numWords; i++) {
        int found = 0;
        for (int j = 0; j < numWordCounts; j++) {
            if (strcmp(words[i], wordCounts[j].word) == 0) {
                wordCounts[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            wordCounts[numWordCounts].word = words[i];
            wordCounts[numWordCounts].count = 1;
            numWordCounts++;
        }
    }

    // Sort the word counts in descending order
    qsort(wordCounts, numWordCounts, sizeof(WordCount), compareWordCounts);

    // Print the top 10 most frequent words
    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < 10 && i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    // Check if the message is spam
    int isSpam = 0;
    for (int i = 0; i < numWordCounts; i++) {
        if (strcmp(wordCounts[i].word, "spam") == 0 || strcmp(wordCounts[i].word, "viagra") == 0 || strcmp(wordCounts[i].word, "casino") == 0) {
            isSpam = 1;
            break;
        }
    }

    if (isSpam) {
        printf("The message is spam.\n");
    } else {
        printf("The message is not spam.\n");
    }

    return 0;
}