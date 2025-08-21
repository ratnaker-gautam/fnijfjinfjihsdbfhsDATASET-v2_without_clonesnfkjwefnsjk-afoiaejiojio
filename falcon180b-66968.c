//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *file;
    char word[MAX_WORD_LEN];
    char line[1000];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LEN) {
                printf("Error: Word '%s' is too long.\n", token);
            } else {
                for (i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, token) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == numWords) {
                    strcpy(words[numWords].word, token);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Total number of words: %d\n", numWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}