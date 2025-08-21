//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define THRESHOLD 0.7

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readWords(char *filename, WordCount *words) {
    FILE *file = fopen(filename, "r");
    char line[MAX_WORD_LENGTH];

    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\r\n\f\v");
        while (token!= NULL) {
            strcpy(words[hash(token)].word, token);
            words[hash(token)].count++;
            token = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(file);
}

int hash(char *word) {
    unsigned int hash = 0;
    int i = 0;

    while (word[i]!= '\0') {
        hash = (hash * 31) ^ tolower(word[i]);
        i++;
    }

    return hash % MAX_WORDS;
}

int isSpam(WordCount *words, char *message) {
    int i = 0;
    int spamCount = 0;

    while (message[i]!= '\0') {
        char *token = strtok(message, " \t\r\n\f\v");
        int index = hash(token);

        if (words[index].count > 0) {
            spamCount++;
        }

        i += strlen(token) + 1;
    }

    double spamPercentage = (double)spamCount / strlen(message) * 100;

    return spamPercentage >= THRESHOLD;
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <training_data> <message>\n", argv[0]);
        return 1;
    }

    WordCount words[MAX_WORDS];
    readWords(argv[1], words);

    char message[MAX_WORD_LENGTH];
    strcpy(message, argv[2]);

    if (isSpam(words, message)) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }

    return 0;
}