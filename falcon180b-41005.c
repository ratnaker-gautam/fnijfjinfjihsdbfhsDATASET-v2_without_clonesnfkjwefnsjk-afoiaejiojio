//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *wordA = (struct WordFrequency *)a;
    struct WordFrequency *wordB = (struct WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    int wordIndex = 0;
    struct WordFrequency wordFrequencies[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read in words from file and store in array
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            strcpy(word, token);

            // Convert word to lowercase and remove non-alphabetic characters
            int i = 0;
            while (isalpha(word[i])) {
                i++;
            }
            word[i] = '\0';

            if (wordIndex >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                exit(1);
            }

            strcpy(wordFrequencies[wordIndex].word, word);
            wordFrequencies[wordIndex].frequency = 1;
            wordIndex++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Sort words alphabetically
    qsort(wordFrequencies, wordIndex, sizeof(struct WordFrequency), compareWords);

    // Print word frequencies
    for (int i = 0; i < wordIndex; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    fclose(file);

    return 0;
}