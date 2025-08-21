//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 5

struct record {
    char name[20];
    int age;
    float salary;
    char address[50];
};

struct database {
    int num_records;
    struct record records[MAX_RECORDS];
};

void init_database(struct database *db) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        db->records[i].name[0] = 'A' + (rand() % 26);
        db->records[i].age = rand() % 100;
        db->records[i].salary = rand() % 10000;
        strcpy(db->records[i].address, "Somewhere in the world");
    }
    db->num_records = MAX_RECORDS;
}

void add_record(struct database *db, char *name, int age, float salary, char *address) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].name, name) > 0) {
            break;
        }
    }
    if (i == db->num_records) {
        db->num_records++;
        memcpy(&db->records[i], name, sizeof(struct record));
    }
}

void print_records(struct database *db) {
    int i;
    for (i = 0; i < db->num_records; i++) {
        printf("%s %d %f %s\n", db->records[i].name, db->records[i].age, db->records[i].salary, db->records[i].address);
    }
}

int main() {
    struct database db;
    init_database(&db);

    char name[] = "John Doe";
    int age = 35;
    float salary = 50000.50;
    char address[] = "123 Main St";

    add_record(&db, name, age, salary, address);

    print_records(&db);

    return 0;
}