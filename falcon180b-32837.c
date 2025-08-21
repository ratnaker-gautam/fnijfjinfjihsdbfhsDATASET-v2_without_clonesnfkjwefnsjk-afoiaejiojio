//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA_SIZE 100
#define MAX_NUM_RECORDS 100

typedef struct {
    char data[MAX_DATA_SIZE];
    int data_size;
} Record;

typedef struct {
    Record records[MAX_NUM_RECORDS];
    int num_records;
} Database;

void init_database(Database* db) {
    db->num_records = 0;
}

int add_record(Database* db, char* data) {
    if (db->num_records >= MAX_NUM_RECORDS) {
        printf("Error: Database is full\n");
        return -1;
    }

    Record* record = &db->records[db->num_records];
    strncpy(record->data, data, MAX_DATA_SIZE);
    record->data_size = strlen(data);
    db->num_records++;

    return 0;
}

int search_record(Database* db, char* keyword) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (strstr(db->records[i].data, keyword)) {
            printf("Record found: %s\n", db->records[i].data);
            return 0;
        }
    }
    printf("Record not found\n");
    return -1;
}

int main() {
    Database db;
    init_database(&db);

    add_record(&db, "John Doe");
    add_record(&db, "Jane Smith");
    add_record(&db, "Alice Johnson");

    search_record(&db, "Doe");
    search_record(&db, "Smith");
    search_record(&db, "Johnson");

    return 0;
}