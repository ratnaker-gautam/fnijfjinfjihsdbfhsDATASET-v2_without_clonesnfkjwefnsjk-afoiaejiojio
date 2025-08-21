//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wa = a;
    const WordFrequency *wb = b;
    return strcmp(wa->word, wb->word);
}

int main() {
    FILE *file;
    char line[1000];
    char *word;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    // Open the input file
    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read the input file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        word = strtok(line, ",.!?;:\"'`-");
        while (word!= NULL) {
            // Check if the word is already in the array
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            // If the word is not in the array, add it
            if (!found) {
                strncpy(words[numWords].word, word, MAX_WORD_LEN);
                words[numWords].word[MAX_WORD_LEN - 1] = '\0';
                words[numWords].count = 1;
                numWords++;
            }
            // Get the next word
            word = strtok(NULL, ",.!?;:\"'`-");
        }
    }

    // Sort the array by word
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    // Print the results
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the input file
    fclose(file);
    return 0;
}