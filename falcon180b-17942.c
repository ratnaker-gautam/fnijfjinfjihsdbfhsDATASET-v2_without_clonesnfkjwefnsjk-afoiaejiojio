//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i = 0;

    // Open the file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read each line and count the words
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            int j;
            for (j = 0; j < numWords; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
                if (numWords == MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Print the word counts
    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}