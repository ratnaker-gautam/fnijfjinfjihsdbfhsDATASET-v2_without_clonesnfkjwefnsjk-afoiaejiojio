//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define RECORD_SIZE 5

typedef struct record {
    int id;
    char name[20];
    float score;
} record_t;

typedef struct database {
    record_t records[DATABASE_SIZE];
    int capacity;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].id = i;
        sprintf(db->records[i].name, "Student %d", i);
        db->records[i].score = (float)i / 10.0;
    }
    db->capacity = DATABASE_SIZE;
}

void add_record(database_t *db, record_t record) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        if (db->records[i].id == -1) {
            db->records[i] = record;
            break;
        }
    }
    if (i == db->capacity) {
        printf("Database is full, cannot add new record\n");
        return;
    }
}

void remove_record(database_t *db, int id) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        if (db->records[i].id == id) {
            memset(&db->records[i], 0, sizeof(record_t));
            break;
        }
    }
    if (i == db->capacity) {
        printf("Record not found\n");
        return;
    }
}

void search_record(database_t *db, int id) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        if (db->records[i].id == id) {
            printf("Record found: %d - %s - %f\n", db->records[i].id, db->records[i].name, db->records[i].score);
            return;
        }
    }
    printf("Record not found\n");
}

int main() {
    database_t db;
    init_database(&db);

    add_record(&db, (record_t) {.id = 1, .name = "John", .score = 8.5});
    add_record(&db, (record_t) {.id = 2, .name = "Jane", .score = 9.2});
    add_record(&db, (record_t) {.id = 3, .name = "Bob", .score = 8.1});

    remove_record(&db, 2);

    search_record(&db, 1);
    search_record(&db, 3);

    return 0;
}