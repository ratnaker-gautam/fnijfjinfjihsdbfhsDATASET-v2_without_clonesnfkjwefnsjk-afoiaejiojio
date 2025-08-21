//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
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

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;

    while (1) {
        char line[1024];
        fgets(line, sizeof(line), stdin);
        if (feof(stdin)) {
            break;
        }

        toLowerCase(line);
        char *token = strtok(line, " ,.\n\t");
        while (token) {
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (numWords < MAX_WORDS) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            } else {
                printf("Warning: reached maximum number of words.\n");
                break;
            }
        }
    }

    printf("\nWord count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}