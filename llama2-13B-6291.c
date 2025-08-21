//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <pthread.h>

#define MAX_RECORDS 1000
#define RECORD_SIZE 50

typedef struct record {
    char name[50];
    int age;
} record_t;

typedef struct database {
    record_t records[MAX_RECORDS];
    int capacity;
    int size;
} database_t;

void init_database(database_t *db) {
    int i;

    for (i = 0; i < MAX_RECORDS; i++) {
        db->records[i].name[0] = '\0';
        db->records[i].age = 0;
    }

    db->capacity = MAX_RECORDS;
    db->size = 0;
}

void add_record(database_t *db, char *name, int age) {
    int i;

    for (i = 0; i < db->size; i++) {
        if (strcmp(db->records[i].name, name) > 0) {
            break;
        }
    }

    if (i == db->size) {
        printf("Record already exists\n");
        return;
    }

    strcpy(db->records[i].name, name);
    db->records[i].age = age;
    db->size++;
}

void display_records(database_t *db) {
    int i;

    for (i = 0; i < db->size; i++) {
        printf("%s %d\n", db->records[i].name, db->records[i].age);
    }
}

int search_record(database_t *db, char *name) {
    int i;

    for (i = 0; i < db->size; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    database_t db;

    init_database(&db);

    add_record(&db, "Alice", 25);
    add_record(&db, "Bob", 30);
    add_record(&db, "Charlie", 22);

    display_records(&db);

    int found = search_record(&db, "Bob");
    if (found != -1) {
        printf("Record found at index %d\n", found);
    } else {
        printf("Record not found\n");
    }

    return 0;
}