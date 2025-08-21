//Falcon-180B DATASET v1.0 Category: Memory management ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordFrequency;

int main() {
    char input[MAX_WORD_LENGTH];
    char *words[MAX_WORDS];
    WordFrequency frequencies[MAX_WORDS];
    int numWords = 0;
    int numFrequencies = 0;

    // Initialize all words to NULL
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i] = NULL;
    }

    // Read in words from user input
    printf("Enter words separated by spaces:\n");
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char *word = strtok(input, " ");
        while (word!= NULL) {
            int index = 0;
            while (words[index]!= NULL) {
                index++;
            }
            words[index] = strdup(word);
            frequencies[numFrequencies].word = word;
            frequencies[numFrequencies].count = 1;
            numFrequencies++;
            numWords++;
            word = strtok(NULL, " ");
        }
    }

    // Sort words alphabetically
    for (int i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                char *temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print out word frequencies
    printf("Word frequencies:\n");
    for (int i = 0; i < numFrequencies; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }

    // Free memory used by words array
    for (int i = 0; i < numWords; i++) {
        free(words[i]);
    }

    // Free memory used by frequencies array
    for (int i = 0; i < numFrequencies; i++) {
        free(frequencies[i].word);
    }

    return 0;
}