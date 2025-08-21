//Falcon-180B DATASET v1.0 Category: Database querying ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_SENTENCES 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void initializeDatabase() {
    FILE *fp = fopen("database.txt", "w");
    if (fp == NULL) {
        printf("Error: Unable to open database file for writing.\n");
        exit(1);
    }
    fprintf(fp, "BEGININSTRUCTION\n");
    fclose(fp);
}

void addWord(char *word) {
    FILE *fp = fopen("database.txt", "a");
    if (fp == NULL) {
        printf("Error: Unable to open database file for appending.\n");
        exit(1);
    }
    fprintf(fp, "WORD %s\n", word);
    fclose(fp);
}

void addSentence(char *sentence) {
    FILE *fp = fopen("database.txt", "a");
    if (fp == NULL) {
        printf("Error: Unable to open database file for appending.\n");
        exit(1);
    }
    fprintf(fp, "SENTENCE %s\n", sentence);
    fclose(fp);
}

int main() {
    initializeDatabase();
    addWord("hello");
    addWord("world");
    addSentence("Hello world!");
    addSentence("How are you today?");
    addSentence("I am doing well, thank you.");
    return 0;
}