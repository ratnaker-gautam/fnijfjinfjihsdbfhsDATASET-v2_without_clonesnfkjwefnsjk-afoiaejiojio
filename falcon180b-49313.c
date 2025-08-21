//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_KEY_LENGTH 100
#define MAX_DATA_LENGTH 1000

struct record {
    char key[MAX_KEY_LENGTH];
    char data[MAX_DATA_LENGTH];
};

void insert(struct record *table, int num_records, char *key, char *data) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(table[i].key, key) == 0) {
            strcpy(table[i].data, data);
            return;
        }
    }
    strcpy(table[num_records].key, key);
    strcpy(table[num_records].data, data);
    num_records++;
}

void delete(struct record *table, int num_records, char *key) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(table[i].key, key) == 0) {
            memmove(&table[i], &table[i + 1], (num_records - i - 1) * sizeof(struct record));
            num_records--;
            return;
        }
    }
}

void search(struct record *table, int num_records, char *key) {
    int i;
    for (i = 0; i < num_records; i++) {
        if (strcmp(table[i].key, key) == 0) {
            printf("%s\n", table[i].data);
            return;
        }
    }
    printf("Not found\n");
}

void print(struct record *table, int num_records) {
    int i;
    for (i = 0; i < num_records; i++) {
        printf("%s %s\n", table[i].key, table[i].data);
    }
}

int main() {
    int i, num_records = 0;
    struct record table[MAX_RECORDS];

    insert(table, num_records, "John", "Doe");
    insert(table, num_records, "Jane", "Doe");
    insert(table, num_records, "Bob", "Smith");
    insert(table, num_records, "Alice", "Johnson");
    insert(table, num_records, "Charlie", "Brown");

    print(table, num_records);

    delete(table, num_records, "John");

    print(table, num_records);

    search(table, num_records, "Alice");

    return 0;
}