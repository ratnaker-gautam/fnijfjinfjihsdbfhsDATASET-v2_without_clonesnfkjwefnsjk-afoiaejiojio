//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define RECORD_SIZE 5

typedef struct record {
    int id;
    float age;
    char gender[5];
} record_t;

typedef struct database {
    record_t records[DATABASE_SIZE];
    int capacity;
} database_t;

void initialize_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].id = i % 10;
        db->records[i].age = (float)i / 10.0;
        strcpy(db->records[i].gender, "Male");
    }
    db->capacity = DATABASE_SIZE;
}

void add_record(database_t *db, record_t record) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        if (db->records[i].id == record.id) {
            // Update existing record
            db->records[i].age += record.age;
            strcpy(db->records[i].gender, record.gender);
            break;
        }
    }
    if (i == db->capacity) {
        // Add new record
        memcpy(&db->records[i], &record, sizeof(record_t));
        db->capacity++;
    }
}

void display_database(database_t *db) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        printf("%d: %f %s\n", db->records[i].id, db->records[i].age, db->records[i].gender);
    }
}

int main() {
    srand(time(NULL));
    database_t db;
    initialize_database(&db);

    record_t record;
    record.id = 5;
    record.age = 25.5;
    record.gender[0] = 'M';

    add_record(&db, record);
    add_record(&db, record);
    add_record(&db, record);

    display_database(&db);

    return 0;
}