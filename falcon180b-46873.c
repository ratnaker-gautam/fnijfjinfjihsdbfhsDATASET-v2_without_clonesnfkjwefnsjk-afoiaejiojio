//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_INDEX_SIZE 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_INDEX_SIZE];
    int numRecords;
} Index;

Index createIndex() {
    Index index;
    index.numRecords = 0;
    return index;
}

void addRecord(Index *index, char *key, char *value) {
    if (index->numRecords >= MAX_INDEX_SIZE) {
        printf("Index is full.\n");
        return;
    }
    strcpy(index->records[index->numRecords].key, key);
    strcpy(index->records[index->numRecords].value, value);
    index->numRecords++;
}

void searchIndex(Index *index, char *key) {
    int i;
    for (i = 0; i < index->numRecords; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            printf("%s: %s\n", index->records[i].key, index->records[i].value);
        }
    }
}

int main() {
    Index index = createIndex();
    addRecord(&index, "apple", "red");
    addRecord(&index, "banana", "yellow");
    addRecord(&index, "cherry", "red");
    searchIndex(&index, "apple");
    searchIndex(&index, "orange");
    return 0;
}