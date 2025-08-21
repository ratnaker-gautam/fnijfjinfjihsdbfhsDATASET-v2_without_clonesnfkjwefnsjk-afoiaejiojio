//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100
#define MAX_INDEX_SIZE 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_INDEX_SIZE];
    int size;
} Index;

void create_index(Index *index) {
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

void insert_record(Index *index, char *key, char *value) {
    int i;
    for (i = 0; i < index->size; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            strcpy(index->records[i].value, value);
            return;
        }
    }
    if (index->size >= MAX_INDEX_SIZE) {
        printf("Error: Index is full.\n");
        return;
    }
    strcpy(index->records[index->size].key, key);
    strcpy(index->records[index->size].value, value);
    index->size++;
}

void delete_record(Index *index, char *key) {
    int i;
    for (i = 0; i < index->size; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            memmove(&index->records[i], &index->records[i+1], (index->size - i - 1) * sizeof(Record));
            index->size--;
            return;
        }
    }
}

void print_index(Index *index) {
    int i;
    for (i = 0; i < index->size; i++) {
        printf("%s -> %s\n", index->records[i].key, index->records[i].value);
    }
}

int main() {
    Index index;
    create_index(&index);

    insert_record(&index, "apple", "red");
    insert_record(&index, "banana", "yellow");
    insert_record(&index, "cherry", "red");

    print_index(&index);

    delete_record(&index, "banana");

    print_index(&index);

    return 0;
}