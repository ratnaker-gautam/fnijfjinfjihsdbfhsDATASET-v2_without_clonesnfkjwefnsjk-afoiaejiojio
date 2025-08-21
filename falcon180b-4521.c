//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_INDEX_SIZE 10000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    int size;
    Record records[MAX_INDEX_SIZE];
} Index;

void initialize_index(Index *index) {
    index->size = 0;
}

int search_index(Index *index, char *key) {
    int i;
    for (i = 0; i < index->size; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

void add_record(Index *index, char *key, char *value) {
    int i;
    for (i = 0; i < index->size; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            strcpy(index->records[i].value, value);
            return;
        }
    }
    if (index->size >= MAX_INDEX_SIZE) {
        printf("Index is full\n");
        return;
    }
    strcpy(index->records[index->size].key, key);
    strcpy(index->records[index->size].value, value);
    index->size++;
}

void delete_record(Index *index, char *key) {
    int i;
    i = search_index(index, key);
    if (i == -1) {
        printf("Record not found\n");
        return;
    }
    index->size--;
    for (int j = i; j < index->size; j++) {
        index->records[j] = index->records[j + 1];
    }
}

void print_index(Index *index) {
    int i;
    for (i = 0; i < index->size; i++) {
        printf("%s : %s\n", index->records[i].key, index->records[i].value);
    }
}

int main() {
    Index index;
    initialize_index(&index);

    add_record(&index, "John", "123 Main St.");
    add_record(&index, "Jane", "456 Elm St.");
    add_record(&index, "Bob", "789 Oak St.");

    print_index(&index);

    delete_record(&index, "Jane");

    print_index(&index);

    return 0;
}