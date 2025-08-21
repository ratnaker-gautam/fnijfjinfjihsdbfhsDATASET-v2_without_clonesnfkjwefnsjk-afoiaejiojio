//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define NUM_BUCKETS 256

typedef struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int hashFunction(const char *str) {
    int hash = 5381;
    int c;

    for (int i = 0; str[i]; i++) {
        hash = ((hash << 5) + hash) + str[i];
    }

    return hash % NUM_BUCKETS;
}

void processLine(char line[], Word *wordBucket) {
    char word[MAX_WORD_LENGTH];
    int hashVal;
    char *token;

    toLowerCase(line);
    token = strtok(line, " ,.!?");

    while (token != NULL) {
        strcpy(word, token);
        hashVal = hashFunction(word);
        wordBucket[hashVal].count++;

        toLowerCase(token);
        token = strtok(NULL, " ,.!?");
    }
}

int main() {
    Word wordBucket[NUM_BUCKETS];
    char line[MAX_LINE_LENGTH];

    for (int i = 0; i < NUM_BUCKETS; i++) {
        wordBucket[i].count = 0;
    }

    while (fgets(line, MAX_LINE_LENGTH, stdin) != NULL) {
        processLine(line, wordBucket);
    }

    printf("\nWord Frequencies:\n");

    for (int i = 0; i < NUM_BUCKETS; i++) {
        if (wordBucket[i].count > 0) {
            printf("\n%s: %d", wordBucket[i].word, wordBucket[i].count);
        }
    }

    return 0;
}