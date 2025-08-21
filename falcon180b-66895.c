//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NUM_WORDS 10000
#define NUM_CHARS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *spamFile;
    char spamText[NUM_CHARS];
    int numWords = 0;
    WordCount words[NUM_WORDS];
    int i, j, k;
    char *token;

    // Open spam file
    spamFile = fopen("spam.txt", "r");
    if (spamFile == NULL) {
        printf("Error opening spam file\n");
        exit(1);
    }

    // Read spam text into buffer
    fseek(spamFile, 0, SEEK_END);
    fseek(spamFile, 0, SEEK_SET);
    fread(spamText, sizeof(char), NUM_CHARS, spamFile);
    fclose(spamFile);

    // Convert all characters to lowercase
    for (i = 0; i < strlen(spamText); i++) {
        spamText[i] = tolower(spamText[i]);
    }

    // Tokenize spam text into words
    token = strtok(spamText, ",.!?;:");
    while (token!= NULL) {
        if (numWords >= NUM_WORDS) {
            printf("Error: too many words in spam file\n");
            exit(1);
        }
        strcpy(words[numWords].word, token);
        words[numWords].count = 1;
        numWords++;
        token = strtok(NULL, ",.!?;:");
    }

    // Print word counts
    printf("Spam word counts:\n");
    for (i = 0; i < numWords; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].count += words[j].count;
                words[j].count = 0;
            }
        }
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}