//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Function to add a record to the database
void addRecord(int *database, int size, int record) {
    database[size] = record;
    size++;
}

// Function to delete a record from the database
void deleteRecord(int *database, int size, int record) {
    int i;
    for (i = 0; i < size; i++) {
        if (database[i] == record) {
            for (int j = i; j < size - 1; j++) {
                database[j] = database[j + 1];
            }
            size--;
            break;
        }
    }
}

// Function to search for a record in the database
int searchRecord(int *database, int size, int record) {
    int i;
    for (i = 0; i < size; i++) {
        if (database[i] == record) {
            return i;
        }
    }
    return -1;
}

// Function to print the database
void printDatabase(int *database, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", database[i]);
    }
    printf("\n");
}

int main() {
    int database[100];
    int size = 0;

    addRecord(database, size, 1);
    addRecord(database, size, 2);
    addRecord(database, size, 3);
    addRecord(database, size, 4);
    addRecord(database, size, 5);

    printf("Initial database:\n");
    printDatabase(database, size);

    deleteRecord(database, size, 3);
    printf("\nAfter deleting record 3:\n");
    printDatabase(database, size);

    int record = searchRecord(database, size, 3);
    if (record!= -1) {
        printf("Record 3 found at index %d\n", record);
    } else {
        printf("Record 3 not found\n");
    }

    return 0;
}