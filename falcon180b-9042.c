//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[100];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    srand(time(NULL));

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, 100, file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                break;
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;

            for (i = 0; i < numWords - 1; i++) {
                if (strcmp(words[i].word, words[numWords].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            numWords++;

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}