//Falcon-180B DATASET v1.0 Category: File handling ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    WordCount words[26];
    int i, j;

    // Open the file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        token = strtok(line, ",.!?;:\"'()[]{}<>");
        while (token!= NULL) {
            // Check if the word is a letter
            if (isalpha(token[0])) {
                // Find the word in the array of words
                for (i = 0; i < 26; i++) {
                    if (strcmp(words[i].word, token) == 0) {
                        // Increment the count for the word
                        words[i].count++;
                        break;
                    }
                }
                // If the word is not found, add it to the array
                if (i == 26) {
                    strcpy(words[j].word, token);
                    words[j].count = 1;
                    j++;
                }
            }
            // Get the next word
            token = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }
    }

    // Print the word count for each word
    printf("Word count:\n");
    for (i = 0; i < 26; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    // Close the file
    fclose(file);

    return 0;
}