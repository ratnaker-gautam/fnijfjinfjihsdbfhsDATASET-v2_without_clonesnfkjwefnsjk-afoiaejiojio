//Falcon-180B DATASET v1.0 Category: Educational ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *word1 = a;
    const Word *word2 = b;
    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read input file
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Split line into words
        word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            // Check if word is already in array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    found = 1;
                    words[i].count++;
                    break;
                }
            }

            // Add new word to array
            if (!found) {
                strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
                words[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
                words[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Sort words alphabetically
    qsort(words, numWords, sizeof(Word), compareWords);

    // Print word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(file);

    return 0;
}