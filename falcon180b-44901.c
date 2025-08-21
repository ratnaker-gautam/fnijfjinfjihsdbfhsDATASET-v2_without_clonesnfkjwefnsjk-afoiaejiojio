//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Split the line into words
        char *word = strtok(line, " \t\n\r\f,.?!;:");
        while (word!= NULL) {
            // Check if we have reached the maximum number of words
            if (numWords >= MAX_NUM_WORDS) {
                printf("Warning: Maximum number of words reached.\n");
                break;
            }

            // Add the word to the array
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;

            // Get the next word
            word = strtok(NULL, " \t\n\r\f,.?!;:");
        }
    }

    // Sort the words by count
    for (i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[i].count < words[j].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the input file
    fclose(file);

    return 0;
}