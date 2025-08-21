//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 10

typedef struct Record {
    char name[20];
    int age;
    float salary;
} Record;

Record records[MAX_RECORDS];

void initializeRecords() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        records[i].name[0] = '\0';
        records[i].age = 0;
        records[i].salary = 0.0f;
    }
}

void addRecord(char *name, int age, float salary) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] == '\0') {
            strcpy(records[i].name, name);
            records[i].age = age;
            records[i].salary = salary;
            return;
        }
    }

    printf("Error: Database full!\n");
}

void printRecords() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (records[i].name[0] != '\0') {
            printf("Name: %s, Age: %d, Salary: %.2f\n", records[i].name, records[i].age, records[i].salary);
        }
    }
}

int main() {
    initializeRecords();

    addRecord("John Doe", 25, 50000.0f);
    addRecord("Jane Doe", 30, 60000.0f);
    addRecord("Jack Sparrow", 40, 70000.0f);

    printRecords();

    return 0;
}