//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATABASE_SIZE 1000
#define MAX_RECORD_SIZE 100

typedef struct {
    int id;
    char name[MAX_RECORD_SIZE];
    int age;
} Record;

typedef struct {
    Record records[MAX_DATABASE_SIZE];
    int numRecords;
} Database;

void initDatabase(Database *db) {
    db->numRecords = 0;
}

int addRecord(Database *db, Record record) {
    if (db->numRecords >= MAX_DATABASE_SIZE) {
        return -1;
    }
    db->records[db->numRecords++] = record;
    return 0;
}

int searchRecord(Database *db, int id) {
    for (int i = 0; i < db->numRecords; i++) {
        if (db->records[i].id == id) {
            return i;
        }
    }
    return -1;
}

void printRecord(Record record) {
    printf("ID: %d, Name: %s, Age: %d\n", record.id, record.name, record.age);
}

int main() {
    Database db;
    initDatabase(&db);
    addRecord(&db, (Record){1, "John", 25});
    addRecord(&db, (Record){2, "Jane", 30});
    addRecord(&db, (Record){3, "Doe", 40});
    int idToSearch = 2;
    int index = searchRecord(&db, idToSearch);
    if (index!= -1) {
        printRecord(db.records[index]);
    } else {
        printf("Record not found\n");
    }
    return 0;
}