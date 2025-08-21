//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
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

int isSameWord(char *str1, char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);

    if (len1 != len2)
        return 0;

    for (int i = 0; i < len1; i++) {
        if (str1[i] != str2[i])
            return 0;
    }

    return 1;
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1000];

    printf("Roses are red,\nViolets are blue,\n");

    while (fgets(line, sizeof(line), stdin)) {
        toLowerCase(line);
        char *token = strtok(line, " ");

        if (token == NULL)
            continue;

        for (int i = 0; i < numWords; i++) {
            if (isSameWord(words[i].word, token)) {
                words[i].count++;
                break;
            }
        }

        for (int i = numWords; i < MAX_WORDS && strcmp(token, words[i].word); i++) {
            strcpy(words[i].word, token);
            words[i].count = 1;
            numWords++;
        }
    }

    printf("\nAnd words are like,\n");
    printf("Your sweet whispers,\n");
    printf("I count them, cherish them,\n");
    printf("In the depths of my heart.\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}