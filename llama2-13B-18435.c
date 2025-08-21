//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>

#define DB_FILE "database.db"
#define MAX_RECORDS 100
#define RECORD_SIZE 50

typedef struct record {
    char name[50];
    int age;
} record_t;

typedef struct database {
    int num_records;
    record_t records[MAX_RECORDS];
} database_t;

void init_database(database_t *db) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        db->records[i].name[0] = '\0';
        db->records[i].age = 0;
    }
    db->num_records = 0;
}

void add_record(database_t *db, char *name, int age) {
    if (db->num_records >= MAX_RECORDS) {
        printf("Error: Database is full, cannot add more records\n");
        return;
    }
    strcpy(db->records[db->num_records].name, name);
    db->records[db->num_records].age = age;
    db->num_records++;
}

void read_record(database_t *db, int index) {
    printf("Record %d: %s (%d)\n", index, db->records[index].name, db->records[index].age);
}

void delete_record(database_t *db, int index) {
    if (index < 0 || index >= db->num_records) {
        printf("Error: Invalid record index\n");
        return;
    }
    for (int i = index; i < db->num_records - 1; i++) {
        db->records[i] = db->records[i + 1];
    }
    db->num_records--;
}

int main() {
    database_t db;
    init_database(&db);

    // Add some records
    add_record(&db, "Alice", 25);
    add_record(&db, "Bob", 30);
    add_record(&db, "Charlie", 20);

    // Read some records
    read_record(&db, 0);
    read_record(&db, 1);
    read_record(&db, 2);

    // Delete a record
    delete_record(&db, 1);

    // Read the remaining records
    read_record(&db, 0);
    read_record(&db, 2);

    return 0;
}