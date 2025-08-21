//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    // Open the file
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    // Read in the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            // Convert the word to lowercase
            for (i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }
            // Check if the word is already in the array
            for (j = 0; j < numWords; j++) {
                if (strcmp(token, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            // If the word is not in the array, add it
            if (j == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
                if (numWords >= MAX_WORDS) {
                    printf("Error: maximum number of words reached.\n");
                    exit(1);
                }
            }
            token = strtok(NULL, " ");
        }
    }

    // Print the word counts
    printf("Word counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);
    return 0;
}