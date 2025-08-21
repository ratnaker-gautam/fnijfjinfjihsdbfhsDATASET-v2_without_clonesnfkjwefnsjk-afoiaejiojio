//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_NUM_WORDS 10000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    int i, j;

    // Check if the correct number of arguments are provided
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file for reading
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        j = 0;
        while ((word[j] = strtok(line, " \t\n\r\f\v"))!= NULL) {
            // Check if we have reached the maximum number of words
            if (numWords == MAX_NUM_WORDS) {
                fprintf(stderr, "Error: Maximum number of words exceeded\n");
                return 1;
            }

            // Check if the word is already in the array
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    // Increment the count of the existing word
                    words[i].count++;
                    break;
                }
            }

            // Add the new word to the array
            if (i == numWords) {
                strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
                words[numWords].count = 1;
                numWords++;
            }
        }
    }

    // Close the file
    fclose(fp);

    // Print the word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}