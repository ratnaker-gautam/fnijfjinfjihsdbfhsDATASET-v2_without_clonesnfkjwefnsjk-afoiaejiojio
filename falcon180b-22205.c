//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int main() {
    char input[MAX_WORD_LENGTH];
    char *words[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter text to analyze: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to lowercase
    for (i = 0; input[i]!= '\0'; i++) {
        input[i] = tolower(input[i]);
    }

    // Tokenize input into words
    char *token = strtok(input, " ");
    while (token!= NULL && numWords < MAX_WORDS) {
        words[numWords] = token;
        numWords++;
        token = strtok(NULL, " ");
    }

    // Count frequency of each word
    WordFrequency frequencies[MAX_WORDS];
    for (i = 0; i < numWords; i++) {
        frequencies[i].word = words[i];
        frequencies[i].frequency = 1;
    }
    for (i = 0; i < numWords; i++) {
        int j;
        for (j = i + 1; j < numWords; j++) {
            if (strcmp(frequencies[i].word, frequencies[j].word) == 0) {
                frequencies[i].frequency++;
                frequencies[j].frequency = 0;
            }
        }
    }

    // Print frequency of each word
    for (i = 0; i < numWords; i++) {
        if (frequencies[i].frequency > 0) {
            printf("%s: %d\n", frequencies[i].word, frequencies[i].frequency);
        }
    }

    return 0;
}