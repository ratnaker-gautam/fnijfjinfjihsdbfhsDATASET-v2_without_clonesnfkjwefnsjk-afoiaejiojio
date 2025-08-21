//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50
#define MAX_NAME_SIZE 30

typedef struct {
    char name[MAX_NAME_SIZE];
    int age;
    char address[MAX_FIELD_SIZE];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int numRecords;
} Database;

void createDatabase(Database* db) {
    db->numRecords = 0;
}

void addRecord(Database* db, Record r) {
    if (db->numRecords >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    db->records[db->numRecords++] = r;
}

void deleteRecord(Database* db, char* name) {
    int i;
    for (i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            db->numRecords--;
            memmove(&db->records[i], &db->records[i+1], sizeof(Record) * (db->numRecords - i));
            break;
        }
    }
}

void printRecords(Database* db) {
    int i;
    for (i = 0; i < db->numRecords; i++) {
        printf("Name: %s\nAge: %d\nAddress: %s\n\n", db->records[i].name, db->records[i].age, db->records[i].address);
    }
}

int main() {
    Database db;
    createDatabase(&db);

    Record r1 = {"John Smith", 25, "123 Main St."};
    Record r2 = {"Jane Doe", 30, "456 Elm St."};

    addRecord(&db, r1);
    addRecord(&db, r2);

    printRecords(&db);

    deleteRecord(&db, "John Smith");

    printRecords(&db);

    return 0;
}