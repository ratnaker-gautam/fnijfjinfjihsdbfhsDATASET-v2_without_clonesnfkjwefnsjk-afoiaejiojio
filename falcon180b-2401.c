//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    // Read in the words
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Remove the newline character
        line[strcspn(line, "\n")] = '\0';

        // Split the line into words
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Check if we've reached the maximum number of words
            if (numWords == MAX_WORDS) {
                printf("Error: too many words in input file.\n");
                fclose(file);
                return 1;
            }

            // Add the word to the array
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;

            // Get the next word
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Close the input file
    fclose(file);

    // Sort the words by frequency
    for (i = 0; i < numWords - 1; i++) {
        int j;
        for (j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the word count
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}