//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define RECORD_SIZE 50

typedef struct record {
    char name[20];
    int age;
    float height;
} record_t;

typedef struct database {
    record_t records[DATABASE_SIZE];
    int capacity;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        db->records[i].name[0] = 'A' + (rand() % 26);
        db->records[i].age = rand() % 100;
        db->records[i].height = (float)rand() / RAND_MAX;
    }
    db->capacity = DATABASE_SIZE;
}

void add_record(database_t *db, record_t *record) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        if (db->records[i].name[0] == record->name[0]) {
            break;
        }
    }
    if (i == db->capacity) {
        printf("Database is full, cannot add more records\n");
        return;
    }
    memcpy(&db->records[i], record, sizeof(record_t));
    db->capacity++;
}

void display_records(database_t *db) {
    int i;
    for (i = 0; i < db->capacity; i++) {
        printf("%s %d %f\n", db->records[i].name, db->records[i].age, db->records[i].height);
    }
}

int main() {
    database_t db;
    record_t record;

    srand(time(NULL));

    init_database(&db);

    while (1) {
        printf("Add a new record: ");
        scanf("%19s %d %f", record.name, &record.age, &record.height);
        add_record(&db, &record);
        display_records(&db);
    }

    return 0;
}