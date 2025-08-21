//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *file;
    char line[1024];
    char *word;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    // Read input file
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line
        word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            // Check if word is already in array
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            // Add word to array if not already present
            if (!found) {
                strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
                words[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
                words[numWords].count = 1;
                numWords++;
            }
            // Move to next word
            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    // Close input file
    fclose(file);

    // Sort array by word count
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word frequency
    printf("Word Frequency:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}