//Falcon-180B DATASET v1.0 Category: Text processing ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 500

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int wordCount = 0;
    WordCount words[MAX_WORDS];

    if (argc < 2) {
        printf("Error: Please specify a text file to process.\n");
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        int i = 0;

        while (word!= NULL && i < MAX_WORDS) {
            strcpy(words[i].word, word);
            words[i].count = 1;
            i++;

            word = strtok(NULL, " \t\n\r\f\v");
        }

        wordCount += i;
    }

    fclose(file);

    printf("Total number of words: %d\n", wordCount);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}