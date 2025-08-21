//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50

typedef struct {
    char word[WORD_SIZE];
    int count;
} Word;

void toLowerCase(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (isupper(str[i]))
            str[i] = tolower(str[i]);
        i++;
    }
}

int main(int argc, char *argv[]) {
    Word words[MAX_WORDS];
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), fp) != NULL) {
        toLowerCase(line);
        token = strtok(line, " ,.\t\n\r\f\v");
        while (token != NULL) {
            int i;
            for (i = 0; i < numWords && strcmp(words[i].word, token) != 0; i++);

            if (i < numWords)
                words[i].count++;
            else {
                if (numWords < MAX_WORDS) {
                    strcpy(words[numWords].word, token);
                    words[numWords++].count = 1;
                } else {
                    printf("Maximum number of words reached\n");
                    break;
                }
            }
            token = strtok(NULL, " ,.\t\n\r\f\v");
        }
    }

    fclose(fp);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}