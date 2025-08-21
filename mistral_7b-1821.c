//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LEN 50

typedef struct {
    char word[WORD_LEN];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1000];

    printf("Dear Love,\n\n");
    printf("I will count the words in this letter you write,\n");
    printf("To know the depth of your feelings,\n");
    printf("And the beauty of your words,\n");
    printf("Just like roses need water,\n");
    printf("Words need to be counted.\n\n");

    while (fgets(line, sizeof(line), stdin)) {
        toLowerCase(line);
        char *token = strtok(line, " .,\n\t");
        while (token != NULL) {
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    return 1;
                }
                strcpy(words[numWords].word, token);
                words[numWords++].count = 1;
            }

            token = strtok(NULL, " .,\n\t");
        }
    }

    printf("\nYour beautiful words:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    printf("\nWith all my love,\nYour Programmer");

    return 0;
}