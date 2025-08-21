//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_INDEX_SIZE 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    Record records[MAX_INDEX_SIZE];
    int numRecords;
} Index;

void createIndex(Index *index) {
    index->numRecords = 0;
}

int searchIndex(Index *index, char *key) {
    int i;
    for (i = 0; i < index->numRecords; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

void insertRecord(Index *index, char *key, char *value) {
    if (index->numRecords >= MAX_INDEX_SIZE) {
        printf("Index is full.\n");
        return;
    }
    int i = searchIndex(index, key);
    if (i!= -1) {
        strcpy(index->records[i].value, value);
    } else {
        strcpy(index->records[index->numRecords].key, key);
        strcpy(index->records[index->numRecords].value, value);
        index->numRecords++;
    }
}

void deleteRecord(Index *index, char *key) {
    int i = searchIndex(index, key);
    if (i!= -1) {
        memmove(&index->records[i], &index->records[i+1], (index->numRecords - i - 1) * sizeof(Record));
        index->numRecords--;
    }
}

void printIndex(Index *index) {
    int i;
    for (i = 0; i < index->numRecords; i++) {
        printf("%s -> %s\n", index->records[i].key, index->records[i].value);
    }
}

int main() {
    Index index;
    createIndex(&index);

    insertRecord(&index, "apple", "red");
    insertRecord(&index, "banana", "yellow");
    insertRecord(&index, "cherry", "red");

    printIndex(&index);

    deleteRecord(&index, "banana");

    printIndex(&index);

    return 0;
}