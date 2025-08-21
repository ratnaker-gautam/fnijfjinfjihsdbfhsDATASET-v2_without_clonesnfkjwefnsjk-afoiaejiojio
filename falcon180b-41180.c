//Falcon-180B DATASET v1.0 Category: Text processing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char word[MAX_LINE_LENGTH];
    int lineNumber = 0;
    int wordCount = 0;

    WordCount words[MAX_WORDS];
    memset(words, 0, sizeof(WordCount) * MAX_WORDS);

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        lineNumber++;

        // Tokenize line
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            // Ignore stop words
            if (strcmp(token, "the") == 0 || strcmp(token, "a") == 0 || strcmp(token, "an") == 0) {
                token = strtok(NULL, " \t\n\r\f\v");
                continue;
            }

            // Convert to lowercase
            for (int i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Update word count
            int index = 0;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    index = i;
                    break;
                }
            }
            if (index == 0) {
                // New word
                if (wordCount >= MAX_WORDS) {
                    printf("Error: too many unique words.\n");
                    return 1;
                }
                strcpy(words[wordCount].word, token);
                words[wordCount].count = 1;
                wordCount++;
            } else {
                // Existing word
                words[index].count++;
            }

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(inputFile);

    // Print results
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}