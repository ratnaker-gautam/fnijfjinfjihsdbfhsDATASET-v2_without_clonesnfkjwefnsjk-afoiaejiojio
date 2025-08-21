//Falcon-180B DATASET v1.0 Category: Text processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, " \t\r\n\f\v");
        while (word!= NULL) {
            for (int i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                fclose(file);
                return 1;
            }
            words[numWords].word = strdup(word);
            words[numWords].count = 1;
            numWords++;
            word = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    for (int i = 0; i < numWords; i++) {
        free(words[i].word);
    }

    return 0;
}