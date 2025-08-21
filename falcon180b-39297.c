//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

void generateRandomString(char *str, int length) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < length; i++) {
        str[i] = charset[rand() % strlen(charset)];
    }
    str[length] = '\0';
}

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = (const WordFrequency *)a;
    const WordFrequency *wordB = (const WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencyTable(WordFrequency *table, int size) {
    qsort(table, size, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < size; i++) {
        printf("%s\t%d\n", table[i].word, table[i].frequency);
    }
}

int main() {
    srand(time(NULL));

    char text[MAX_SIZE];
    generateRandomString(text, MAX_SIZE);

    WordFrequency table[MAX_SIZE];
    int tableSize = 0;

    char word[MAX_WORD_LENGTH];
    int wordLength;

    char *token = strtok(text, " ");
    while (token!= NULL) {
        wordLength = strlen(token);
        if (wordLength > MAX_WORD_LENGTH) {
            wordLength = MAX_WORD_LENGTH;
        }
        strncpy(word, token, wordLength);
        word[wordLength] = '\0';

        int found = 0;
        for (int i = 0; i < tableSize; i++) {
            if (strcmp(table[i].word, word) == 0) {
                table[i].frequency++;
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(table[tableSize].word, word);
            table[tableSize++].frequency = 1;
        }

        token = strtok(NULL, " ");
    }

    printWordFrequencyTable(table, tableSize);

    return 0;
}