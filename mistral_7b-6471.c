//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int main() {
    FILE *file;
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];
    char word[WORD_LENGTH];

    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Unable to open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        toLowerCase(line);
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            strcpy(word, token);
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    int maxCountIndex = 0;
    int maxCount = 0;

    for (int i = 0; i < numWords; i++) {
        if (words[i].count > maxCount) {
            maxCount = words[i].count;
            maxCountIndex = i;
        }
    }

    printf("Word: %s\n", words[maxCountIndex].word);
    printf("Count: %d\n", words[maxCountIndex].count);

    return 0;
}