//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1000];
    char *token;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line
        token = strtok(line, ",.!?;:\"'()[]{}<>");
        while (token!= NULL) {
            // Check if the word is already in the array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    // Increase the frequency of the word
                    words[i].frequency++;
                    found = 1;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (!found) {
                strncpy(words[numWords].word, token, MAX_WORD_LENGTH);
                words[numWords].frequency = 1;
                numWords++;
            }

            token = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }
    }

    // Sort the words by frequency
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    // Print the word frequency table
    printf("Word\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    // Close the file
    fclose(file);

    return 0;
}