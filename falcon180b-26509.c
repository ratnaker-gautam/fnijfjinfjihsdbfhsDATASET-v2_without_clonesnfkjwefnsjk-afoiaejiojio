//Falcon-180B DATASET v1.0 Category: Text processing ; Style: excited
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
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i = 0;

    // Open the file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *p = line;

        // Convert the line to lowercase
        while (*p!= '\0') {
            *p = tolower(*p);
            p++;
        }

        // Tokenize the line into words
        char *token = strtok(line, " \t\n\r\f\v,.?!;:");
        while (token!= NULL) {
            // Check if the word is already in the array
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, token) == 0) {
                    // If the word is already in the array, increment its count
                    words[i].count++;
                    break;
                }
            }
            // If the word is not in the array, add it to the array
            if (i == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            // Get the next token
            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    // Close the file
    fclose(file);

    // Print the word count for each word
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}