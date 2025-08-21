//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SIZE 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void addWord(WordFrequency *wordFrequency, char *word) {
    int i;
    for (i = 0; i < wordFrequency->frequency; i++) {
        if (strcmp(wordFrequency->word[i], word) == 0) {
            wordFrequency->frequency++;
            return;
        }
    }
    strcpy(wordFrequency->word[wordFrequency->frequency], word);
    wordFrequency->frequency++;
}

void printWordFrequency(WordFrequency *wordFrequency) {
    int i;
    for (i = 0; i < wordFrequency->frequency; i++) {
        printf("%s: %d\n", wordFrequency->word[i], wordFrequency->frequency);
    }
}

int main() {
    FILE *file;
    char line[MAX_SIZE];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequency = {0};

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_SIZE, file)!= NULL) {
        int i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                strcat(word, tolower(line[i]));
            } else {
                if (strlen(word) > 0) {
                    addWord(&wordFrequency, word);
                    strcpy(word, "");
                }
            }
            i++;
        }
        if (strlen(word) > 0) {
            addWord(&wordFrequency, word);
            strcpy(word, "");
        }
    }

    printWordFrequency(&wordFrequency);

    return 0;
}