//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[1000];
    char *token;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read file line by line
    while (fgets(line, 1000, file)!= NULL) {
        // Remove trailing newline character
        line[strcspn(line, "\n")] = '\0';

        // Tokenize line into words
        token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            // Convert word to lowercase
            for (i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Check if word is already in array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add new word to array if not found
            if (!found) {
                if (numWords >= MAX_NUM_WORDS) {
                    printf("Error: Too many words.\n");
                    exit(1);
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.!?;:");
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