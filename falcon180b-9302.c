//Falcon-180B DATASET v1.0 Category: Text processing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *file;
    char line[1000];
    char *token;
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Too many words\n");
                exit(1);
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(file);

    printf("Enter a word to search for: ");
    scanf("%s", line);

    for (i = 0; i < numWords; i++) {
        if (strcmp(line, words[i].word) == 0) {
            printf("Found %s %d times\n", words[i].word, words[i].count);
        }
    }

    return 0;
}