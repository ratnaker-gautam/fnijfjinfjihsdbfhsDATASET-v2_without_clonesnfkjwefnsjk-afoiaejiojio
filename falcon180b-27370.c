//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the input file
    fp = fopen("input.txt", "r");
    if (!fp) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Initialize all words to zero
    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Check if the word is already in the array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add the word to the array if it's not already there
            if (!found) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;

                if (numWords == MAX_WORDS) {
                    printf("Error: too many unique words.\n");
                    exit(1);
                }
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    // Print the word count table
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the input file
    fclose(fp);

    return 0;
}