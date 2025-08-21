//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50
#define MAX_AGE 120

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Record;

void addRecord(Record *database, int numRecords, char *name, int age) {
    if (numRecords >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    strcpy(database[numRecords].name, name);
    database[numRecords].age = age;
    numRecords++;
}

void deleteRecord(Record *database, int numRecords, char *name) {
    int i;

    for (i = 0; i < numRecords; i++) {
        if (strcmp(database[i].name, name) == 0) {
            memmove(&database[i], &database[i+1], (numRecords - i - 1) * sizeof(Record));
            numRecords--;
            break;
        }
    }
}

void displayRecord(Record record) {
    printf("Name: %s\n", record.name);
    printf("Age: %d\n", record.age);
}

void searchRecord(Record *database, int numRecords, char *name) {
    int i;

    for (i = 0; i < numRecords; i++) {
        if (strcmp(database[i].name, name) == 0) {
            displayRecord(database[i]);
            break;
        }
    }

    if (i == numRecords) {
        printf("Record not found.\n");
    }
}

int main() {
    Record database[MAX_RECORDS];
    int numRecords = 0;

    addRecord(database, numRecords, "John Doe", 25);
    addRecord(database, numRecords, "Jane Smith", 30);

    displayRecord(database[0]);
    displayRecord(database[1]);

    searchRecord(database, numRecords, "John Doe");
    searchRecord(database, numRecords, "Bob Johnson");

    deleteRecord(database, numRecords, "John Doe");

    return 0;
}