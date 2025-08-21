//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DB_SIZE 100
#define RECORD_SIZE 50

typedef struct record {
    char name[50];
    int age;
    float height;
} record_t;

typedef struct database {
    record_t records[DB_SIZE];
    int count;
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < DB_SIZE; i++) {
        sprintf(db->records[i].name, "Person %d", i);
        db->records[i].age = (int)((double)i / 10);
        db->records[i].height = (float)((double)i * 0.5);
    }
    db->count = DB_SIZE;
}

void add_record(database_t *db, char *name, int age, float height) {
    int i;
    for (i = 0; i < DB_SIZE; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            db->records[i].age = age;
            db->records[i].height = height;
            return;
        }
    }
    printf("Record not found\n");
}

void display_records(database_t *db) {
    int i;
    for (i = 0; i < DB_SIZE; i++) {
        printf("%s %d %f\n", db->records[i].name, db->records[i].age, db->records[i].height);
    }
}

int main() {
    database_t db;
    init_database(&db);

    add_record(&db, "Alice", 25, 1.65);
    add_record(&db, "Bob", 30, 1.8);
    add_record(&db, "Charlie", 20, 1.75);

    display_records(&db);

    return 0;
}