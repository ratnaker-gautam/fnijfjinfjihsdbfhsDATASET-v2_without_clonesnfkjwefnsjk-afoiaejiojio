//Falcon-180B DATASET v1.0 Category: File handling ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    WordCount words[10]; // limit to 10 words for simplicity
    int numWords = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // read each line from the file
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        // tokenize the line into words
        char *token = strtok(line, " ");
        while (token!= NULL) {
            // check if the word is already in the array
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    // if it is, increment the count
                    words[i].count++;
                    break;
                }
            }
            // if it's not in the array, add it
            if (i == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
                if (numWords == 10) {
                    printf("Error: too many unique words\n");
                    exit(1);
                }
            }
            token = strtok(NULL, " ");
        }
    }

    // print the word count for each unique word
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // close the file
    fclose(file);

    return 0;
}