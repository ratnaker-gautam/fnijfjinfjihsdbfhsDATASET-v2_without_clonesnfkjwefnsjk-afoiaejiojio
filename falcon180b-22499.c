//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50
#define MAX_QUERIES 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} Database;

void initDatabase(Database* db) {
    db->numWords = 0;
}

void addWord(Database* db, char* word) {
    if (db->numWords >= MAX_WORDS) {
        printf("Error: database is full\n");
        return;
    }
    WordCount* wc = &db->words[db->numWords];
    strncpy(wc->word, word, MAX_WORD_LENGTH);
    wc->count = 1;
    db->numWords++;
}

void printDatabase(Database* db) {
    for (int i = 0; i < db->numWords; i++) {
        printf("%s: %d\n", db->words[i].word, db->words[i].count);
    }
}

void queryDatabase(Database* db, char* query) {
    char* token = strtok(query, " ");
    while (token!= NULL) {
        WordCount* wc = NULL;
        for (int i = 0; i < db->numWords; i++) {
            if (strcmp(db->words[i].word, token) == 0) {
                wc = &db->words[i];
                break;
            }
        }
        if (wc == NULL) {
            printf("No results found for '%s'\n", token);
        } else {
            printf("%s: %d\n", token, wc->count);
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    Database db;
    initDatabase(&db);
    addWord(&db, "hello");
    addWord(&db, "world");
    addWord(&db, "hello");
    printDatabase(&db);
    queryDatabase(&db, "hello");
    queryDatabase(&db, "world");
    queryDatabase(&db, "foo");
    return 0;
}