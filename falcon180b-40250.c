//Falcon-180B DATASET v1.0 Category: Educational ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *file;
    char line[1000];
    char *word;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    srand(time(NULL));

    // Initialize all word frequencies to 0
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Open input file
    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read input file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Tokenize line into words
        word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            // Convert word to lowercase
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Check if word is already in array
            for (j = 0; j < numWords; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    // Word found, increment frequency
                    words[j].count++;
                    break;
                }
            }

            // Word not found, add to array
            if (j == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    // Sort words by frequency
    for (i = 0; i < numWords - 1; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                // Swap words
                WordFrequency temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word frequencies
    printf("Word Frequencies:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(file);

    return 0;
}