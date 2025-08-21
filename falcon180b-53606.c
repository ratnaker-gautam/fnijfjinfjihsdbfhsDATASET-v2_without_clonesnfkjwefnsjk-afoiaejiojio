//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 64
#define MAX_WORDS_PER_LINE 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordFrequency wordFrequency[MAX_WORDS_PER_LINE];
    int numWords = 0;

    // Open the file
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read each line and count the frequency of each word
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            // Check if the word is already in the array
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, wordFrequency[i].word) == 0) {
                    wordFrequency[i].count++;
                    break;
                }
            }
            // If not, add it to the array
            if (i == numWords) {
                strcpy(wordFrequency[numWords].word, word);
                wordFrequency[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Sort the array by word count
    qsort(wordFrequency, numWords, sizeof(WordFrequency), compareWords);

    // Print the results
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequency[i].word, wordFrequency[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}