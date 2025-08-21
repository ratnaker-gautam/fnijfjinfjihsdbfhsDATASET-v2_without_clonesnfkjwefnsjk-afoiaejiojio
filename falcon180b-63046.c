//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 50
#define BLOCK_SIZE 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void insertWord(char *word, int count) {
    WordCount *hashTable = (WordCount *) malloc(MAX_WORDS * sizeof(WordCount));
    int index = hash(word) % MAX_WORDS;
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (hashTable[i].word[0] == '\0') {
            index = i;
            break;
        }
    }

    strcpy(hashTable[index].word, word);
    hashTable[index].count = count;
}

int hash(char *word) {
    int hash = 0;
    int i;

    for (i = 0; i < strlen(word); i++) {
        hash += tolower(word[i]) - 'a';
    }

    return hash;
}

void printHashTable() {
    WordCount *hashTable = (WordCount *) malloc(MAX_WORDS * sizeof(WordCount));
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (hashTable[i].word[0]!= '\0') {
            printf("%s %d\n", hashTable[i].word, hashTable[i].count);
        }
    }
}

int main() {
    char word[MAX_WORD_LENGTH];
    char line[MAX_WORD_LENGTH * 10];
    FILE *file;
    int count = 0;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH * 10, file)!= NULL) {
        char *token = strtok(line, " \n\t\r\f\v,.?!;:");

        while (token!= NULL) {
            strcpy(word, token);
            insertWord(word, ++count);
            token = strtok(NULL, " \n\t\r\f\v,.?!;:");
        }
    }

    fclose(file);
    printHashTable();

    return 0;
}