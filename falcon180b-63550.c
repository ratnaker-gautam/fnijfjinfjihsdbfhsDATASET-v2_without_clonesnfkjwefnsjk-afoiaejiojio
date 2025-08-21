//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50

typedef struct Record {
    int id;
    char name[MAX_FIELD_SIZE];
    char address[MAX_FIELD_SIZE];
} Record;

typedef struct Database {
    Record records[MAX_RECORDS];
    int num_records;
} Database;

void createDatabase(Database* db) {
    db->num_records = 0;
}

void addRecord(Database* db, Record* record) {
    if (db->num_records >= MAX_RECORDS) {
        printf("Database is full.\n");
        return;
    }
    memcpy(&db->records[db->num_records], record, sizeof(Record));
    db->num_records++;
}

void displayRecords(Database* db) {
    printf("ID\tName\tAddress\n");
    for (int i = 0; i < db->num_records; i++) {
        printf("%d\t%s\t%s\n", db->records[i].id, db->records[i].name, db->records[i].address);
    }
}

void searchRecord(Database* db, int id) {
    for (int i = 0; i < db->num_records; i++) {
        if (db->records[i].id == id) {
            printf("ID: %d\nName: %s\nAddress: %s\n", db->records[i].id, db->records[i].name, db->records[i].address);
            return;
        }
    }
    printf("Record not found.\n");
}

int main() {
    Database db;
    createDatabase(&db);

    Record record1 = {1, "John Doe", "123 Main St."};
    addRecord(&db, &record1);

    Record record2 = {2, "Jane Doe", "456 Elm St."};
    addRecord(&db, &record2);

    displayRecords(&db);

    searchRecord(&db, 1);
    searchRecord(&db, 3);

    return 0;
}