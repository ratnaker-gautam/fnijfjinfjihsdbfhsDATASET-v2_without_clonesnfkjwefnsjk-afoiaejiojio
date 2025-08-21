//Falcon-180B DATASET v1.0 Category: Text processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LEN];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    // Open the file for reading
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        token = strtok(line, " \t\n\r\f\v.,?!;:\"'");
        while (token!= NULL) {
            // Check if we have reached the maximum number of words
            if (numWords >= MAX_WORDS) {
                printf("Warning: Maximum number of words reached.\n");
                break;
            }

            // Add the word to the array of word counts
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;

            // Get the next token
            token = strtok(NULL, " \t\n\r\f\v.,?!;:\"'");
        }
    }

    // Close the file
    fclose(file);

    // Print the word counts
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}