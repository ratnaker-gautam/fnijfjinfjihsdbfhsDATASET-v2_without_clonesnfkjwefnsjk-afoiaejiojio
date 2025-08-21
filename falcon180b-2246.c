//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *w1 = (WordFrequency *)a;
    WordFrequency *w2 = (WordFrequency *)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordFrequency words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, 1000, inputFile)!= NULL) {
        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Split line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Convert word to lowercase
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Check if word is already in the array
            WordFrequency *foundWord = bsearch(word, words, wordCount, sizeof(WordFrequency), compareWords);
            if (foundWord == NULL) {
                // Add new word to array
                strcpy(foundWord->word, word);
                foundWord->frequency = 1;
                wordCount++;
            } else {
                // Increment frequency of existing word
                foundWord->frequency++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    // Sort words by frequency
    qsort(words, wordCount, sizeof(WordFrequency), compareWords);

    // Print word frequency table
    printf("Word\tFrequency\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}