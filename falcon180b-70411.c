//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_SIZE 20

typedef struct {
    char word[WORD_SIZE];
    int count;
} Word;

int main() {
    FILE *fp;
    char line[100];
    Word words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    fp = fopen("example.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, 100, fp)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
                if (numWords == MAX_WORDS) {
                    printf("Max number of words reached\n");
                    break;
                }
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}