//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 50
#define MAX_FIELDS 10
#define MAX_FIELD_LEN 20

typedef struct {
    char name[MAX_FIELD_LEN];
    int age;
    float salary;
    char address[MAX_FIELD_LEN];
} Record;

typedef struct {
    Record data[MAX_RECORDS];
    int current;
} Database;

void initDB(Database *db) {
    db->current = -1;
}

int searchDB(Database *db, const char *name) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(db->data[i].name, name) == 0) {
            db->current = i;
            return 1;
        }
    }
    return 0;
}

void addRecord(Database *db, const char *name, int age, float salary, const char *address) {
    if (db->current >= MAX_RECORDS - 1) {
        printf("Database is full.\n");
        return;
    }

    strcpy(db->data[++db->current].name, name);
    db->data[db->current].age = age;
    db->data[db->current].salary = salary;
    strcpy(db->data[db->current].address, address);
}

void printRecord(const Record *r) {
    printf("Name: %s\n", r->name);
    printf("Age: %d\n", r->age);
    printf("Salary: %.2f\n", r->salary);
    printf("Address: %s\n", r->address);
}

int main() {
    Database db;
    initDB(&db);

    addRecord(&db, "John Doe", 30, 3500.5, "123 Main St");
    addRecord(&db, "Jane Smith", 25, 2500.0, "456 Elm St");

    if (searchDB(&db, "John Doe")) {
        printRecord(&db.data[db.current]);
    } else {
        printf("Record not found.\n");
    }

    searchDB(&db, "Jane Smith");
    printRecord(&db.data[db.current]);

    return 0;
}