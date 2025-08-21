//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

void searchFile(FILE* file, char* searchString, WordCount* wordCounts) {
    char line[WORD_LENGTH];
    char* word = strtok(line, " \t\n\r\f\v");
    while (word!= NULL) {
        if (strcmp(word, searchString) == 0) {
            for (int i = 0; i < MAX_WORDS; i++) {
                if (wordCounts[i].word[0] == '\0') {
                    strcpy(wordCounts[i].word, word);
                    wordCounts[i].count = 1;
                    break;
                } else if (strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
        }
        word = strtok(NULL, " \t\n\r\f\v");
    }
}

int main() {
    FILE* file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char searchString[WORD_LENGTH];
    printf("Enter search string: ");
    scanf("%s", searchString);

    WordCount wordCounts[MAX_WORDS];
    memset(wordCounts, 0, sizeof(wordCounts));

    searchFile(file, searchString, wordCounts);

    fclose(file);

    printf("Search results:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].word[0]!= '\0') {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }

    return 0;
}