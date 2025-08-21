//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main() {
    char input[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Split input string into words
    char *word = strtok(input, " \t\n\r\f\v,.?!;:");
    while (word!= NULL) {
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, words[i].word) == 0) {
                // Word already exists, update frequency
                words[i].frequency++;
                break;
            }
        }
        if (i == numWords) {
            // New word, add to list
            strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
            words[numWords].frequency = 1;
            numWords++;
        }
        word = strtok(NULL, " \t\n\r\f\v,.?!;:");
    }

    // Sort words by frequency
    for (i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[j].frequency > words[i].frequency) {
                WordFrequency temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word frequency
    printf("Word\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}