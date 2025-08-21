//Falcon-180B DATASET v1.0 Category: Database querying ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MAX_DATABASE_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} Database;

void initializeDatabase(Database *db) {
    db->numWords = 0;
}

int addWord(Database *db, char *word) {
    int i;
    for (i = 0; i < db->numWords; i++) {
        if (strcmp(db->words[i].word, word) == 0) {
            db->words[i].count++;
            return 0;
        }
    }
    if (db->numWords >= MAX_WORDS) {
        printf("Error: database is full\n");
        return 1;
    }
    strcpy(db->words[db->numWords].word, word);
    db->words[db->numWords].count = 1;
    db->numWords++;
    return 0;
}

void printWordFrequencies(Database *db) {
    int i;
    for (i = 0; i < db->numWords; i++) {
        printf("%s: %d\n", db->words[i].word, db->words[i].count);
    }
}

int main() {
    Database db;
    initializeDatabase(&db);
    char word[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a word (or type 'quit' to exit): ");
        scanf("%s", word);
        if (strcmp(word, "quit") == 0) {
            break;
        }
        if (addWord(&db, word)!= 0) {
            printf("Error: database is full\n");
            continue;
        }
    }
    printWordFrequencies(&db);
    return 0;
}