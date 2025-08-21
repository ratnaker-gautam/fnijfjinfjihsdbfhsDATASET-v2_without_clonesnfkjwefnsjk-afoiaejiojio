//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Cyberpunk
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
    FILE *fp;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    fp = fopen("cyberpunk.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Read in the file line by line
    while (fgets(line, sizeof(line), fp)!= NULL) {
        // Split the line into words
        char *token = strtok(line, " ");
        while (token!= NULL) {
            // Convert the word to lowercase
            strcpy(word, token);
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Check if the word is already in the array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is not found, add it to the array
            if (!found) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words exceeded\n");
                    exit(1);
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " ");
        }
    }

    // Print out the word counts
    printf("Word Counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(fp);

    return 0;
}