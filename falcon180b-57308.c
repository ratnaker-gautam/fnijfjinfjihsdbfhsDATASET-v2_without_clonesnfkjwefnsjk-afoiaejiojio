//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_NUM_INDEXES 100

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    char name[MAX_KEY_SIZE];
    int type;
    int size;
    int num_records;
    Record records[MAX_NUM_INDEXES];
} Index;

void create_index(Index *index, const char *name, int type, int size) {
    strcpy(index->name, name);
    index->type = type;
    index->size = size;
    index->num_records = 0;
}

int add_record(Index *index, const char *key, const char *value) {
    if (index->num_records >= MAX_NUM_INDEXES) {
        printf("Index is full.\n");
        return -1;
    }

    Record record;
    strcpy(record.key, key);
    strcpy(record.value, value);

    index->records[index->num_records++] = record;

    return 0;
}

int search_index(Index *index, const char *key) {
    for (int i = 0; i < index->num_records; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            printf("Record found: %s = %s\n", index->records[i].key, index->records[i].value);
            return 0;
        }
    }

    printf("Record not found.\n");
    return -1;
}

int main() {
    Index index;
    create_index(&index, "example_index", 1, 10);

    add_record(&index, "name", "John Doe");
    add_record(&index, "age", "30");
    add_record(&index, "city", "New York");

    search_index(&index, "name");
    search_index(&index, "age");
    search_index(&index, "city");

    return 0;
}