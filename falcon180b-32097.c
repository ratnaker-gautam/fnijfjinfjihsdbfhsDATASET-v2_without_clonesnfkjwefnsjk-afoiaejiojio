//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH + 1];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    // Open the file
    file = fopen("love_letter.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH + 1, file)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Remove punctuation and split the line into words
        int numWordsInLine = 0;
        char *word = strtok(line, ",.?!;:\"'");
        while (word!= NULL && numWordsInLine < MAX_WORD_LENGTH) {
            strcpy(words[numWords].word, word);
            words[numWords].frequency = 1;
            numWords++;
            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    // Sort the words by frequency
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    // Print the word frequencies
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    // Close the file
    fclose(file);
    return 0;
}