//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 10

typedef struct Record {
    char name[20];
    int age;
    double salary;
} Record;

Record records[MAX_RECORDS];

void insertRecord(Record record) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] == '\0') {
            memcpy(records[i].name, record.name, 20);
            records[i].age = record.age;
            records[i].salary = record.salary;
            return;
        }
    }

    printf("Error: Record insertion failed.\n");
}

void printRecords() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] != '\0') {
            printf("Name: %s, Age: %d, Salary: %.2lf\n", records[i].name, records[i].age, records[i].salary);
        }
    }
}

int main() {
    Record record;

    record.name[0] = 'A';
    record.age = 25;
    record.salary = 50000.0;

    insertRecord(record);

    record.name[0] = 'B';
    record.age = 30;
    record.salary = 60000.0;

    insertRecord(record);

    printRecords();

    return 0;
}