//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_NUM_WORDS 1000

typedef struct {
    char* word;
    int count;
} WordCount;

int main(int argc, char* argv[]) {
    FILE* fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    // Initialize all word counts to 0
    for (i = 0; i < MAX_NUM_WORDS; i++) {
        words[i].count = 0;
    }

    // Open the input file
    if ((fp = fopen(argv[1], "r")) == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        exit(1);
    }

    // Read each line of the input file
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Split the line into words
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            // Ignore common words (e.g. "the", "and", "a")
            if (strcmp(token, "the")!= 0 && strcmp(token, "and")!= 0 && strcmp(token, "a")!= 0) {
                // Check if the word is already in the array
                int found = 0;
                for (i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, token) == 0) {
                        found = 1;
                        break;
                    }
                }

                // If the word is not already in the array, add it
                if (!found) {
                    if (numWords >= MAX_NUM_WORDS) {
                        printf("Error: too many unique words in file\n");
                        exit(1);
                    }
                    strcpy(words[numWords].word, token);
                    numWords++;
                }

                // Increment the word count
                words[i].count++;
            }

            // Get the next word
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Close the input file
    fclose(fp);

    // Print the word counts
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}