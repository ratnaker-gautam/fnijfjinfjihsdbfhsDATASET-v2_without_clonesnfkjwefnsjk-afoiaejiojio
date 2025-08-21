//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <limits.h>

#define MAX_RECORDS 10000
#define MAX_FIELDS 5

struct record {
    char name[50];
    int age;
    float salary;
};

struct database {
    int num_records;
    struct record records[MAX_RECORDS];
};

void init_database(struct database *db) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        strcpy(db->records[i].name, "Person");
        db->records[i].age = 25;
        db->records[i].salary = 50000.0f;
    }
    db->num_records = MAX_RECORDS;
}

void add_record(struct database *db, char *name, int age, float salary) {
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            db->records[i].age = age;
            db->records[i].salary = salary;
            return;
        }
    }
    if (db->num_records == MAX_RECORDS) {
        printf("Database is full, cannot add more records\n");
        return;
    }
    db->num_records++;
    struct record *new_record = malloc(sizeof(struct record));
    strcpy(new_record->name, name);
    new_record->age = age;
    new_record->salary = salary;
    db->records[db->num_records - 1] = *new_record;
}

void display_records(struct database *db) {
    for (int i = 0; i < db->num_records; i++) {
        printf("%s (%d) - %f\n", db->records[i].name, db->records[i].age, db->records[i].salary);
    }
}

int main() {
    struct database db;
    init_database(&db);
    add_record(&db, "John", 28, 60000.0f);
    add_record(&db, "Jane", 32, 80000.0f);
    display_records(&db);
    return 0;
}