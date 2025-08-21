//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define WORD_LENGTH 10

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char line[50];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    // Open the file
    fp = fopen("RomeoAndJuliet.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), fp)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token!= NULL) {
            // Check if the word is already in the array
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            // If the word is not found, add it to the array
            if (!found) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded\n");
                    exit(1);
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " ");
        }
    }

    // Close the file
    fclose(fp);

    // Sort the words by frequency
    for (int i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the word count
    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}