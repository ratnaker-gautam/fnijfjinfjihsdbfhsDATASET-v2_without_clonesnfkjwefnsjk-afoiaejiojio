//Falcon-180B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordCount wordList[MAX_WORDS];

    // Open the file
    file = fopen("text_file.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            // Ignore common words
            if (strcmp(token, "the")!= 0 && strcmp(token, "and")!= 0 && strcmp(token, "a")!= 0 && strcmp(token, "an")!= 0) {
                // Check if the word is already in the list
                int found = 0;
                for (int i = 0; i < wordCount; i++) {
                    if (strcmp(wordList[i].word, token) == 0) {
                        wordList[i].count++;
                        found = 1;
                        break;
                    }
                }
                // If the word is not in the list, add it
                if (!found) {
                    strcpy(wordList[wordCount].word, token);
                    wordList[wordCount].count = 1;
                    wordCount++;
                }
            }
            // Get the next token
            token = strtok(NULL, ",.!?;:");
        }
    }

    // Close the file
    fclose(file);

    // Sort the word list by frequency
    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (wordList[i].count < wordList[j].count) {
                WordCount temp = wordList[i];
                wordList[i] = wordList[j];
                wordList[j] = temp;
            }
        }
    }

    // Print the word list
    printf("Word count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }

    return 0;
}