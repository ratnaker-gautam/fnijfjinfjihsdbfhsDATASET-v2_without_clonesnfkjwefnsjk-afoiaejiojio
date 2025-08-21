//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    int i, j, wordCount = 0;
    WordCount words[MAX_WORDS];

    printf("Enter a sentence: ");
    fgets(input, MAX_WORD_LEN, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Convert input to lowercase
    for (i = 0; i < strlen(input); i++) {
        input[i] = tolower(input[i]);
    }

    // Tokenize input
    char* token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        // Check if word is already in array
        for (j = 0; j < wordCount; j++) {
            if (strcmp(token, words[j].word) == 0) {
                words[j].count++;
                break;
            }
        }

        // Add new word to array
        if (j == wordCount) {
            strcpy(words[wordCount].word, token);
            words[wordCount].count = 1;
            wordCount++;
        }

        token = strtok(NULL, ",.?!;:");
    }

    // Sort array by word frequency
    qsort(words, wordCount, sizeof(WordCount), compareWords);

    // Print top 10 most frequent words
    printf("Top 10 most frequent words:\n");
    for (i = 0; i < 10 && i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}