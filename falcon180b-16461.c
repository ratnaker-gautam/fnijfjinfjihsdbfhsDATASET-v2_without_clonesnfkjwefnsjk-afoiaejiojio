//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 32
#define MAX_INDEX_SIZE 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordIndex;

typedef struct {
    WordIndex index[MAX_INDEX_SIZE];
    int size;
} Database;

void InitializeDatabase(Database *db) {
    memset(db, 0, sizeof(Database));
}

void AddWord(Database *db, char *word) {
    int i;
    for (i = 0; i < db->size; i++) {
        if (strcmp(db->index[i].word, word) == 0) {
            db->index[i].count++;
            return;
        }
    }
    if (db->size >= MAX_INDEX_SIZE) {
        printf("Error: index is full\n");
        return;
    }
    strcpy(db->index[db->size].word, word);
    db->index[db->size].count = 1;
    db->size++;
}

void SearchWord(Database *db, char *word) {
    int i;
    for (i = 0; i < db->size; i++) {
        if (strcmp(db->index[i].word, word) == 0) {
            printf("%s: %d\n", db->index[i].word, db->index[i].count);
            return;
        }
    }
    printf("Not found\n");
}

int main() {
    Database db;
    InitializeDatabase(&db);

    AddWord(&db, "hello");
    AddWord(&db, "world");
    AddWord(&db, "hello");

    SearchWord(&db, "hello");
    SearchWord(&db, "world");
    SearchWord(&db, "foo");

    return 0;
}