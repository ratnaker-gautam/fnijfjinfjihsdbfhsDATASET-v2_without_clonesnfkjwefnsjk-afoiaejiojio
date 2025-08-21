//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compare(const void *a, const void *b) {
    WordFrequency *freqA = (WordFrequency *)a;
    WordFrequency *freqB = (WordFrequency *)b;

    if (freqA->count > freqB->count) {
        return -1;
    } else if (freqA->count < freqB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            // Convert to lowercase and remove non-letter characters
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                } else {
                    token[i] = tolower(token[i]);
                }
            }

            // Check if word is already in array
            int found = 0;
            for (int j = 0; j < numWords; j++) {
                if (strcmp(words[j].word, token) == 0) {
                    words[j].count++;
                    found = 1;
                    break;
                }
            }

            // Add new word to array
            if (!found) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;

                if (numWords >= MAX_WORDS) {
                    printf("Error: Reached maximum number of words.\n");
                    exit(1);
                }
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordFrequency), compare);

    // Print results
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}