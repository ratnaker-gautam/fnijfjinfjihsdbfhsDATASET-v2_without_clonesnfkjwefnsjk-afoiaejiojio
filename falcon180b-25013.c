//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

int main() {
    FILE *file;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    WordFrequency frequencies[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    // Read in the words and count their frequencies
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Error: too many words\n");
                return 2;
            }
            strcpy(frequencies[numWords].word, token);
            frequencies[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " ");
        }
    }

    // Sort the words by frequency
    for (i = 0; i < numWords - 1; i++) {
        int j;
        for (j = i + 1; j < numWords; j++) {
            if (frequencies[j].count > frequencies[i].count) {
                WordFrequency temp = frequencies[i];
                frequencies[i] = frequencies[j];
                frequencies[j] = temp;
            }
        }
    }

    // Print the word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }

    // Close the input file
    fclose(file);
    return 0;
}