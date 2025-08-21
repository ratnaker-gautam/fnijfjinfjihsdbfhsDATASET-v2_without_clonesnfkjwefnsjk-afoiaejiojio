//MISTRAL-7B DATASET v1.0 Category: Database Indexing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RECORDS 1000
#define KEY_SIZE 32
#define DATA_SIZE 512
#define INDEX_SIZE (KEY_SIZE + sizeof(int))

typedef struct {
    char key[KEY_SIZE];
    char data[DATA_SIZE];
} Record;

typedef struct {
    char key[KEY_SIZE];
    int position;
} IndexEntry;

typedef struct {
    IndexEntry index[MAX_RECORDS];
    Record records[MAX_RECORDS];
} Database;

void initDatabase(Database *db) {
    memset(db, 0, sizeof(Database));
}

int search(Database *db, const char *key) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(db->records[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

void insert(Database *db, const char *key, const char *data) {
    int index = search(db, key);
    if (index != -1) {
        printf("Record with key %s already exists.\n", key);
        return;
    }

    strcpy(db->records[MAX_RECORDS - 1].key, key);
    strcpy(db->records[MAX_RECORDS - 1].data, data);

    IndexEntry newEntry = {key, MAX_RECORDS - 1};
    for (int i = 0; i < MAX_RECORDS - 1; i++) {
        if (strcmp(db->index[i].key, key) > 0) {
            memmove(&db->index[i + 1], &db->index[i], sizeof(IndexEntry));
            memmove(&db->records[i + 1], &db->records[i], sizeof(Record));
            strcpy(db->index[i].key, newEntry.key);
            db->index[i].position = MAX_RECORDS - 1;
            break;
        }
    }
}

int main() {
    Database db;
    initDatabase(&db);

    insert(&db, "apple", "An apple a day keeps the doctor away.");
    insert(&db, "banana", "A banana is a fruit.");
    insert(&db, "cherry", "A cherry is a small fruit.");

    int index = search(&db, "banana");
    if (index != -1) {
        printf("Record with key banana found at position %d.\n", index);
    }

    return 0;
}