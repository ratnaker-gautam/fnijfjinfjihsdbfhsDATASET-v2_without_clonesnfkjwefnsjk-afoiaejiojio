//Falcon-180B DATASET v1.0 Category: Text processing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[100];
    int numWords = 0;
    int i;

    printf("Enter some text:\n");
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v,.?!;:");
        while (token!= NULL) {
            if (numWords >= 100) {
                printf("Sorry, can't handle more than 100 words.\n");
                break;
            }
            strcpy(word, token);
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
            }
            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}