//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LEN 50
#define MAX_AGE 120

// Struct for a record
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Record;

// Function prototypes
void createDatabase(Record db[]);
void displayDatabase(Record db[], int numRecords);
void searchDatabase(Record db[], int numRecords, char searchName[]);
void sortDatabase(Record db[], int numRecords, int (*compare)(const void *, const void *));

int compareByName(const void *a, const void *b) {
    Record recordA = *(Record *)a;
    Record recordB = *(Record *)b;

    return strcmp(recordA.name, recordB.name);
}

int compareByAge(const void *a, const void *b) {
    Record recordA = *(Record *)a;
    Record recordB = *(Record *)b;

    return recordA.age - recordB.age;
}

int main() {
    Record database[MAX_RECORDS];
    int numRecords;

    // Create the database with some records
    createDatabase(database);
    numRecords = 5;

    // Display the unsorted database
    printf("Unsorted database:\n");
    displayDatabase(database, numRecords);

    // Sort the database by name
    sortDatabase(database, numRecords, compareByName);
    printf("\nSorted by name:\n");
    displayDatabase(database, numRecords);

    // Sort the database by age
    sortDatabase(database, numRecords, compareByAge);
    printf("\nSorted by age:\n");
    displayDatabase(database, numRecords);

    // Search for a record by name
    char searchName[MAX_NAME_LEN] = "Alice";
    searchDatabase(database, numRecords, searchName);

    return 0;
}

void createDatabase(Record db[]) {
    int i;

    strcpy(db[0].name, "Alice");
    db[0].age = 25;

    strcpy(db[1].name, "Bob");
    db[1].age = 30;

    strcpy(db[2].name, "Charlie");
    db[2].age = 35;

    strcpy(db[3].name, "David");
    db[3].age = 40;

    strcpy(db[4].name, "Eve");
    db[4].age = 45;
}

void displayDatabase(Record db[], int numRecords) {
    int i;

    for (i = 0; i < numRecords; i++) {
        printf("%s (%d years old)\n", db[i].name, db[i].age);
    }
}

void searchDatabase(Record db[], int numRecords, char searchName[]) {
    int i;

    for (i = 0; i < numRecords; i++) {
        if (strcmp(db[i].name, searchName) == 0) {
            printf("Found record for %s (%d years old)\n", db[i].name, db[i].age);
            return;
        }
    }

    printf("No record found for %s\n", searchName);
}

void sortDatabase(Record db[], int numRecords, int (*compare)(const void *, const void *)) {
    qsort(db, numRecords, sizeof(Record), compare);
}