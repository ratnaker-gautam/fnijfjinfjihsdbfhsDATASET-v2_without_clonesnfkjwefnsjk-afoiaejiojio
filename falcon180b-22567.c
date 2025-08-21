//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: realistic
#include <stdio.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    char line[MAX_WORDS * MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token!= NULL) {
            // Check if we have reached the maximum number of words
            if (numWords >= MAX_WORDS) {
                printf("Error: too many words in input file.\n");
                return 1;
            }

            // Check if the word already exists in the frequency table
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, wordFrequencies[i].word) == 0) {
                    // If it does, increment its frequency
                    wordFrequencies[i].count++;
                    break;
                }
            }

            // If the word does not exist, add it to the frequency table
            if (i == numWords) {
                strcpy(wordFrequencies[numWords].word, token);
                wordFrequencies[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " ");
        }
    }

    // Close the input file
    fclose(inputFile);

    // Print the word frequency table
    printf("Word frequency table:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    return 0;
}