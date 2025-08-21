//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char inputLine[1000];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read input file line by line
    while (fgets(inputLine, sizeof(inputLine), inputFile)!= NULL) {
        // Tokenize input line into words
        token = strtok(inputLine, ",.?!;:");
        while (token!= NULL) {
            // Convert word to lowercase
            for (i = 0; i < strlen(token); i++) {
                if (isalpha(token[i])) {
                    token[i] = tolower(token[i]);
                }
            }
            // Check if word already exists in words array
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    // Word exists, increment count
                    words[i].count++;
                    break;
                }
            }
            // Word does not exist, add to words array
            if (i == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
                if (numWords >= MAX_WORDS) {
                    // Maximum number of words reached, exit loop
                    break;
                }
            }
            // Get next word
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close input file
    fclose(inputFile);

    // Print word counts
    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Exit program
    return 0;
}