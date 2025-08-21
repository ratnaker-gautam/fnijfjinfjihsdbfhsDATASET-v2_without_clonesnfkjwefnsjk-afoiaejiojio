//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_RECORDS 1000
#define MAX_NAME_LEN 30
#define MAX_ADDRESS_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    char address[MAX_ADDRESS_LEN];
    int age;
    char gender;
    double salary;
} Record;

void addRecord(Record* records, int* numRecords, char* name, char* address, int age, char gender, double salary) {
    if (*numRecords >= NUM_RECORDS) {
        printf("Database is full, cannot add record\n");
        return;
    }
    strcpy(records[*numRecords].name, name);
    strcpy(records[*numRecords].address, address);
    records[*numRecords].age = age;
    records[*numRecords].gender = gender;
    records[*numRecords].salary = salary;
    *numRecords += 1;
}

void printRecord(Record* records, int numRecords, int index) {
    if (index < 0 || index >= numRecords) {
        printf("Invalid index\n");
        return;
    }
    printf("Name: %s\n", records[index].name);
    printf("Address: %s\n", records[index].address);
    printf("Age: %d\n", records[index].age);
    printf("Gender: %c\n", records[index].gender);
    printf("Salary: %f\n", records[index].salary);
}

void printAllRecords(Record* records, int numRecords) {
    for (int i = 0; i < numRecords; i++) {
        printRecord(records, numRecords, i);
    }
}

int main() {
    srand(time(NULL));

    Record records[NUM_RECORDS];
    int numRecords = 0;

    // Add some records
    addRecord(records, &numRecords, "John", "123 Main St", 25, 'M', 50000.00);
    addRecord(records, &numRecords, "Jane", "456 Elm St", 30, 'F', 60000.00);
    addRecord(records, &numRecords, "Bob", "789 Oak St", 40, 'M', 70000.00);

    // Print all records
    printAllRecords(records, numRecords);

    // Print a specific record
    printRecord(records, numRecords, 1);

    return 0;
}