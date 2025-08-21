//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 100
#define MAX_VALUE_LEN 1000
#define MAX_INDEX_SIZE 1000
#define MAX_INDEX_KEY_LEN 100

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    Record records[MAX_INDEX_SIZE];
    char key[MAX_INDEX_KEY_LEN];
    int numRecords;
} Index;

void createIndex(Index *index, char *key) {
    strcpy(index->key, key);
    index->numRecords = 0;
}

void addRecord(Index *index, Record *record) {
    strcpy(index->records[index->numRecords].key, record->key);
    strcpy(index->records[index->numRecords].value, record->value);
    index->numRecords++;
}

void searchIndex(Index *index, char *key, char **value) {
    int i;
    for (i = 0; i < index->numRecords; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            *value = index->records[i].value;
            return;
        }
    }
    *value = NULL;
}

int main() {
    Index index;
    createIndex(&index, "name");

    Record record1 = {"John", "Doe"};
    addRecord(&index, &record1);

    Record record2 = {"Jane", "Doe"};
    addRecord(&index, &record2);

    char *value;
    searchIndex(&index, "John", &value);
    printf("Value for John: %s\n", value);

    searchIndex(&index, "Jane", &value);
    printf("Value for Jane: %s\n", value);

    searchIndex(&index, "Bob", &value);
    printf("Value for Bob: %s\n", value);

    return 0;
}