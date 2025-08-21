//Falcon-180B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char line[1000];
    char *token;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Tokenize line into words
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Convert word to lowercase and update count in hash table
            for (int i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }
            int index = hash(token);
            if (index >= 0 && index < numWords) {
                wordCounts[index].count++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    // Print word counts in descending order
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}

int hash(char *word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += tolower(word[i]);
    }
    return sum % MAX_WORDS;
}