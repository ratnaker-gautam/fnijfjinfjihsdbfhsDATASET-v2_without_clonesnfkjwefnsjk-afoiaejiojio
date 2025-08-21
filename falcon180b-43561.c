//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORDS];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORDS];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    // Open the file
    file = fopen("sherlock_holmes.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read the file line by line
    while (fgets(line, MAX_WORDS, file)!= NULL) {
        // Split the line into words
        char *word = strtok(line, " ");
        while (word!= NULL) {
            // Check if the word already exists in the array
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    // If it does, increment the count
                    words[i].count++;
                    break;
                }
            }
            // If it doesn't, add it to the array
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, " ");
        }
    }

    // Print the word counts
    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}