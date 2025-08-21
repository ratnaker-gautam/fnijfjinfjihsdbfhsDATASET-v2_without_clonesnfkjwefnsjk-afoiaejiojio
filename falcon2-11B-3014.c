//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RECORDS 100
#define MAX_COLUMNS 10

typedef struct {
    char name[100];
    int age;
    char address[100];
} Record;

typedef struct {
    char name[100];
    int columns;
    Record *records;
} Database;

int main() {
    Database db;

    // Initialize database
    db.columns = 0;
    db.records = NULL;

    // Create records
    for (int i = 0; i < MAX_RECORDS; i++) {
        Record record;
        strcpy(record.name, "Record ");
        record.age = i * 10;
        strcpy(record.address, "Address ");
        strcat(record.name, record.address);
        db.columns++;
        db.records = (Record *)realloc(db.records, sizeof(Record) * db.columns);
        db.records[db.columns - 1] = record;
    }

    // Print records
    printf("Database:\n");
    for (int i = 0; i < db.columns; i++) {
        Record record = db.records[i];
        printf("Name: %s\n", record.name);
        printf("Age: %d\n", record.age);
        printf("Address: %s\n", record.address);
    }

    // Free memory
    for (int i = 0; i < db.columns; i++) {
        Record record = db.records[i];
        free(record.name);
        free(record.address);
    }
    free(db.records);

    return 0;
}