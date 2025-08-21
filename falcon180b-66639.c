//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        int wordCount = 0;
        int wordLength = 0;

        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]);
            }
        }

        // Tokenize the line
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Check if the word is too long
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: Word too long.\n");
                return 1;
            }

            // Check if the word is already in the array
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    // Increase the frequency of the word
                    words[i].frequency++;
                    break;
                }
            }

            // Add the word to the array if it is not already there
            if (i == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].frequency = 1;
                numWords++;
            }

            wordCount++;
            wordLength += strlen(token);

            // Check if the word length limit is reached
            if (wordCount == MAX_WORDS || wordLength == MAX_WORD_LENGTH) {
                break;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close the file
    fclose(file);

    // Print the word frequency
    printf("Word frequency:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}