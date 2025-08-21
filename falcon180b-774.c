//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_TOTAL_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_TOTAL_WORDS];
    int numWords = 0;
    int i, j;

    // Open the file
    file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Convert line to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Split line into words
        char *token = strtok(line, ",.?!;:\"'`-");
        while (token!= NULL) {
            // Check if word is already in array
            for (j = 0; j < numWords; j++) {
                if (strcmp(words[j].word, token) == 0) {
                    // Word already exists, increment count
                    words[j].count++;
                    break;
                }
            }
            // Word does not exist, add it to array
            if (j == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            // Get next word
            token = strtok(NULL, ",.?!;:\"'`-");
        }
    }

    // Print word counts
    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}