//Falcon-180B DATASET v1.0 Category: Text processing ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open input file for reading
    if ((inputFile = fopen(argv[1], "r")) == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    // Read file line by line
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        // Convert line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Count number of words in line
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            numWords++;
            if (numWords == MAX_WORDS) {
                printf("Error: maximum number of words (%d) exceeded\n", MAX_WORDS);
                return 1;
            }

            // Check if word already exists in array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add new word to array
            if (!found) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    // Sort words by frequency in descending order
    for (i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word frequency
    printf("Word frequency:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(inputFile);

    return 0;
}