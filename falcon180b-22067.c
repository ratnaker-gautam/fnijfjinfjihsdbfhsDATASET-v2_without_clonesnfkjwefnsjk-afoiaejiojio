//Falcon-180B DATASET v1.0 Category: Text processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount words[100];
    int numWords = 0;
    int i, j;

    // Open file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Tokenize line into words
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Check if word is already in hash table
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    // Word found, increment count
                    words[i].count++;
                    break;
                }
            }
            // Word not found, add to hash table
            if (i == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
                if (numWords == 100) {
                    // Hash table is full, exit loop
                    break;
                }
            }
            // Get next token
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Print word counts
    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close file
    fclose(file);

    return 0;
}