//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_ROWS 100
#define MAX_COLUMNS 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char city[MAX_NAME_LENGTH];
    float salary;
} record_t;

typedef struct {
    record_t *data;
    int num_rows;
    int num_columns;
} database_t;

void create_database(database_t *db) {
    db->data = (record_t *)malloc(MAX_ROWS * sizeof(record_t));
    db->num_rows = 0;
    db->num_columns = 0;
}

void destroy_database(database_t *db) {
    free(db->data);
}

void add_record(database_t *db, char *name, int age, char *city, float salary) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: database is full.\n");
        return;
    }

    record_t record;
    strncpy(record.name, name, MAX_NAME_LENGTH);
    record.age = age;
    strncpy(record.city, city, MAX_NAME_LENGTH);
    record.salary = salary;

    db->data[db->num_rows++] = record;
}

void print_record(record_t record) {
    printf("Name: %s\n", record.name);
    printf("Age: %d\n", record.age);
    printf("City: %s\n", record.city);
    printf("Salary: $%.2f\n", record.salary);
}

void print_database(database_t *db) {
    for (int i = 0; i < db->num_rows; i++) {
        print_record(db->data[i]);
    }
}

int main() {
    database_t db;
    create_database(&db);

    add_record(&db, "John Doe", 30, "New York", 50000);
    add_record(&db, "Jane Smith", 25, "Los Angeles", 45000);
    add_record(&db, "Bob Johnson", 35, "Chicago", 60000);

    print_database(&db);

    destroy_database(&db);

    return 0;
}