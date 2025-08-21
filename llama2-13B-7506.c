//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define MAX_RECORDS 1000
#define RECORD_SIZE 50

typedef struct record {
    char name[50];
    int age;
    float salary;
} record_t;

typedef struct database {
    int num_records;
    record_t records[MAX_RECORDS];
} database_t;

void init_database(database_t *db) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        db->records[i].name[0] = '\0';
        db->records[i].age = 0;
        db->records[i].salary = 0.0;
    }
    db->num_records = 0;
}

void add_record(database_t *db, char *name, int age, float salary) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            db->records[i].age = age;
            db->records[i].salary = salary;
            return;
        }
    }
    if (db->num_records == MAX_RECORDS) {
        printf("Error: Database is full. Cannot add new record.\n");
        return;
    }
    strcpy(db->records[db->num_records].name, name);
    db->records[db->num_records].age = age;
    db->records[db->num_records].salary = salary;
    db->num_records++;
}

void display_records(database_t *db) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        printf("%s %d %f\n", db->records[i].name, db->records[i].age, db->records[i].salary);
    }
}

int main() {
    database_t db;
    init_database(&db);

    // Add some records
    add_record(&db, "John", 30, 100000.0);
    add_record(&db, "Jane", 25, 50000.0);
    add_record(&db, "Bob", 40, 80000.0);

    // Display the records
    display_records(&db);

    return 0;
}