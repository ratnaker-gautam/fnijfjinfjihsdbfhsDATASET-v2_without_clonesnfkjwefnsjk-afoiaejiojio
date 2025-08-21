//Falcon-180B DATASET v1.0 Category: Educational ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH + 1];
    int numWords = 0;
    WordCount words[MAX_WORDS];
    int i = 0;

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read in words from file
    while (fgets(line, MAX_WORD_LENGTH + 1, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached\n");
                break;
            }
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    // Print word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close file
    fclose(file);

    return 0;
}