//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

bool compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *) a;
    WordCount *wc2 = (WordCount *) b;
    return wc1->count > wc2->count;
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORD_COUNT];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Split line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Ignore words shorter than 3 characters
            if (strlen(token) >= 3) {
                strcpy(word, token);
                // Increment count of existing word or add new word
                for (int i = 0; i < numWords; i++) {
                    if (strcmp(word, words[i].word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (numWords < MAX_WORD_COUNT - 1) {
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word frequency
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}