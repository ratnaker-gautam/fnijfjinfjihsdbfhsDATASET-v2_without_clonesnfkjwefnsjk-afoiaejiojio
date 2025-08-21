//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {

    char input[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];

    int numWords = 0;
    int i;

    printf("Enter a string: ");
    fgets(input, MAX_WORD_LEN, stdin);

    char *token = strtok(input, " ");
    while (token!= NULL) {
        strcpy(word, token);
        for (i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        int found = 0;
        for (i = 0; i < numWords; i++) {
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
        if (numWords == MAX_WORDS) {
            break;
        }
        token = strtok(NULL, " ");
    }

    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}