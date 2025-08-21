//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_ROWS 1000
#define MAX_COLS 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    float salary;
} Record;

typedef struct {
    Record records[MAX_ROWS];
    int num_rows;
    int num_cols;
} Database;

void create_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
}

int add_record(Database *db, Record record) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: Maximum number of records reached.\n");
        return -1;
    }

    db->records[db->num_rows] = record;
    db->num_rows++;

    return 0;
}

int search_record(Database *db, char *name) {
    int i;

    for (i = 0; i < db->num_rows; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            printf("Record found:\n");
            printf("Name: %s\n", db->records[i].name);
            printf("Age: %d\n", db->records[i].age);
            printf("Salary: $%.2f\n", db->records[i].salary);
            return 0;
        }
    }

    printf("Record not found.\n");
    return -1;
}

int main() {
    Database db;
    create_database(&db);

    Record record1 = {"John Doe", 30, 50000};
    Record record2 = {"Jane Smith", 28, 60000};

    add_record(&db, record1);
    add_record(&db, record2);

    search_record(&db, "John Doe");
    search_record(&db, "Jane Smith");

    return 0;
}