//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    char input[1000];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;
    FILE *fp;
    char *token;

    // Load spam words from file
    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error loading spam words\n");
        exit(1);
    }
    while ((fgets(input, sizeof(input), fp))!= NULL) {
        token = strtok(input, "\n");
        if (token!= NULL) {
            strcpy(words[numWords].word, token);
            words[numWords].count = 0;
            numWords++;
        }
    }
    fclose(fp);

    // Read input text
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error reading input\n");
        exit(1);
    }
    while ((fgets(input, sizeof(input), fp))!= NULL) {
        token = strtok(input, ",.!?;:");
        while (token!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }
    fclose(fp);

    // Calculate spam score
    int spamScore = 0;
    for (i = 0; i < numWords; i++) {
        spamScore += words[i].count;
    }

    // Print results
    printf("Spam score: %d\n", spamScore);
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}