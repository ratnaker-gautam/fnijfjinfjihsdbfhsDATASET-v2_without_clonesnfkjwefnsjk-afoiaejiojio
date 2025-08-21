//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 10
#define MAX_FIELD_LENGTH 50

typedef struct {
    char *data;
    int length;
} Field;

typedef struct {
    Field fields[MAX_FIELDS];
    int numFields;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int numRecords;
} Database;

void initDatabase(Database *db) {
    db->numRecords = 0;
}

void addRecord(Database *db, Record *record) {
    db->records[db->numRecords++] = *record;
}

void printRecord(Record *record) {
    printf("Record:\n");
    for (int i = 0; i < record->numFields; i++) {
        printf("  %s\n", record->fields[i].data);
    }
}

void printDatabase(Database *db) {
    for (int i = 0; i < db->numRecords; i++) {
        printRecord(&db->records[i]);
    }
}

int main() {
    Database db;
    initDatabase(&db);

    Record record1;
    record1.numFields = 3;

    record1.fields[0].data = "John";
    record1.fields[0].length = strlen("John");

    record1.fields[1].data = "Doe";
    record1.fields[1].length = strlen("Doe");

    record1.fields[2].data = "25";
    record1.fields[2].length = strlen("25");

    addRecord(&db, &record1);

    Record record2;
    record2.numFields = 2;

    record2.fields[0].data = "Jane";
    record2.fields[0].length = strlen("Jane");

    record2.fields[1].data = "Smith";
    record2.fields[1].length = strlen("Smith");

    addRecord(&db, &record2);

    printDatabase(&db);

    return 0;
}