//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 10

typedef struct Record {
    char name[50];
    int age;
    float salary;
} Record;

Record records[MAX_RECORDS];

void insertRecord(Record record) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] == '\0') {
            records[i] = record;
            return;
        }
    }

    printf("Error: Record insertion failed.\n");
}

void printRecords() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] != '\0') {
            printf("Name: %s, Age: %d, Salary: %.2f\n", records[i].name, records[i].age, records[i].salary);
        }
    }
}

int main() {
    Record record1;
    record1.name[0] = '\0';
    record1.age = 25;
    record1.salary = 50000.00;

    insertRecord(record1);

    Record record2;
    record2.name[0] = 'John Doe';
    record2.age = 30;
    record2.salary = 60000.00;

    insertRecord(record2);

    printRecords();

    return 0;
}