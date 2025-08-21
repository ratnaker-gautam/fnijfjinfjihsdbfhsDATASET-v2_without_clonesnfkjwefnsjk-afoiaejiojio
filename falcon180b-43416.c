//Falcon-180B DATASET v1.0 Category: File handling ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount *word_counts;
    int num_words = 0;
    int i;

    // Open the file
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    // Allocate memory for the word counts
    word_counts = (WordCount *) malloc(MAX_WORD_LENGTH * sizeof(WordCount));
    if (word_counts == NULL) {
        printf("Error: could not allocate memory.\n");
        fclose(file);
        return 1;
    }

    // Initialize the word counts to zero
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word_counts[i].count = 0;
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token;
        int word_length;

        // Tokenize the line
        token = strtok(line, " \t\n\r\f\v.,;:!?-");
        while (token!= NULL) {
            // Convert the word to lowercase
            word_length = strlen(token);
            for (i = 0; i < word_length; i++) {
                token[i] = tolower(token[i]);
            }

            // Increment the word count
            num_words++;

            // Update the word count for this word
            int index = token[0] - 'a';
            if (index >= 0 && index < MAX_WORD_LENGTH) {
                word_counts[index].count++;
            }

            // Get the next token
            token = strtok(NULL, " \t\n\r\f\v.,;:!?-");
        }
    }

    // Print the word counts
    printf("Word counts:\n");
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word_counts[i].count > 0) {
            printf("%c: %d\n", i + 'a', word_counts[i].count);
        }
    }

    // Print the total number of words
    printf("\nTotal number of words: %d\n", num_words);

    // Close the file
    fclose(file);

    return 0;
}