//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATABASE_SIZE 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
    int id;
} Record;

int numRecords = 0;
Record database[MAX_DATABASE_SIZE];

int addRecord(char* name, char* value) {
    if (numRecords >= MAX_DATABASE_SIZE) {
        printf("Error: Database is full.\n");
        return -1;
    }

    Record* newRecord = &database[numRecords];
    strcpy(newRecord->name, name);
    strcpy(newRecord->value, value);
    newRecord->id = numRecords;
    numRecords++;

    printf("Record added with ID %d.\n", newRecord->id);
    return 0;
}

int searchRecord(char* name) {
    for (int i = 0; i < numRecords; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Record found with ID %d.\n", database[i].id);
            printf("Name: %s\n", database[i].name);
            printf("Value: %s\n", database[i].value);
            return 0;
        }
    }

    printf("Record not found.\n");
    return -1;
}

int deleteRecord(int id) {
    for (int i = 0; i < numRecords; i++) {
        if (database[i].id == id) {
            printf("Record deleted with ID %d.\n", id);
            numRecords--;
            for (int j = i; j < numRecords; j++) {
                database[j] = database[j+1];
            }
            return 0;
        }
    }

    printf("Record not found.\n");
    return -1;
}

int main() {
    addRecord("John", "Doe");
    addRecord("Jane", "Doe");
    searchRecord("John");
    deleteRecord(1);
    searchRecord("John");
    return 0;
}