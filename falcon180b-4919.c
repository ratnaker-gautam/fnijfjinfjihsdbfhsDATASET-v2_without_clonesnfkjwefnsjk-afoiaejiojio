//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Structure to hold word and its count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;
    int j;

    // Check if file name is provided
    if (argc < 2) {
        printf("Please provide a file name.\n");
        return 1;
    }

    // Open file for reading
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        char *token = strtok(line, " \t\n\r\f\v,.?!;:");
        while (token!= NULL) {
            // Check if word is already in array
            for (j = 0; j < numWords; j++) {
                if (strcmp(token, words[j].word) == 0) {
                    // Increment count if word is found
                    words[j].count++;
                    break;
                }
            }
            // Add new word to array if not found
            if (j == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
                if (numWords == MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }
            }
            // Get next token
            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    // Print word counts
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close file
    fclose(file);

    return 0;
}