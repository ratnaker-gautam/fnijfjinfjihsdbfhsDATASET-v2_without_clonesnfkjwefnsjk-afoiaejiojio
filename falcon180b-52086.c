//Falcon-180B DATASET v1.0 Category: Educational ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 5000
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
    char line[1000];
    char *token;
    int numWords = 0;
    struct WordFrequency *wordFrequencies = NULL;

    // Open the input file
    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read the input file and count the frequency of each word
    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words exceeded.\n");
                break;
            }

            int wordLength = strlen(token);

            if (wordLength > MAX_WORD_LENGTH) {
                printf("Word is too long.\n");
                break;
            }

            strcpy(wordFrequencies[numWords].word, token);
            wordFrequencies[numWords].frequency = 1;

            numWords++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Sort the words alphabetically
    qsort(wordFrequencies, numWords, sizeof(struct WordFrequency), compareWords);

    // Print the word frequencies
    printf("Word frequencies:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    // Free the memory used for the word frequencies
    free(wordFrequencies);

    fclose(file);

    return 0;
}