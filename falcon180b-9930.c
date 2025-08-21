//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_INDEX_SIZE 100

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    Record records[MAX_INDEX_SIZE];
    int num_records;
} Index;

void create_index(Index* index) {
    index->num_records = 0;
}

int add_record(Index* index, char* key, char* value) {
    if (index->num_records >= MAX_INDEX_SIZE) {
        return -1;
    }

    Record record;
    strcpy(record.key, key);
    strcpy(record.value, value);

    index->records[index->num_records++] = record;

    return 0;
}

int search_index(Index* index, char* key, char* value) {
    for (int i = 0; i < index->num_records; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            strcpy(value, index->records[i].value);
            return 0;
        }
    }

    return -1;
}

int main() {
    Index index;
    create_index(&index);

    add_record(&index, "Alice", "123 Main St");
    add_record(&index, "Bob", "456 Elm St");
    add_record(&index, "Charlie", "789 Oak St");

    char value[MAX_VALUE_SIZE];
    search_index(&index, "Bob", value);
    printf("Bob lives at %s\n", value);

    return 0;
}