//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH * 2];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        numWords = 0;

        // Tokenize the line
        char *token = strtok(line, " \t\n\r\f\v,.?!;:");
        while (token!= NULL) {
            // Check if the word is already in the array
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    // Word already exists, increment count
                    words[i].count++;
                    break;
                }
            }

            // Word does not exist, add it to the array
            if (i == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }

            // Get the next token
            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    // Print the word count
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}