//Gemma-7B DATASET v1.0 Category: Database querying ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORD_SIZE 50
#define MAX_QUERY_SIZE 100

typedef struct Record {
    char name[MAX_RECORD_SIZE];
    int age;
    double salary;
} Record;

Record records[MAX_RECORD_SIZE];

void insertRecord(char *name, int age, double salary) {
    int i = 0;
    for (; i < MAX_RECORD_SIZE && records[i].name[0] != '\0'; i++) {}
    records[i].name[0] = '\0';
    strcpy(records[i].name, name);
    records[i].age = age;
    records[i].salary = salary;
}

void queryRecords(char *query) {
    int i = 0;
    for (; i < MAX_RECORD_SIZE && records[i].name[0] != '\0'; i++) {
        int match = 1;
        for (int j = 0; j < MAX_QUERY_SIZE && query[j] != '\0'; j++) {
            if (records[i].name[j] != query[j]) {
                match = 0;
            }
        }
        if (match) {
            printf("Name: %s, Age: %d, Salary: %.2lf\n", records[i].name, records[i].age, records[i].salary);
        }
    }
}

int main() {
    insertRecord("John Doe", 25, 50000);
    insertRecord("Jane Doe", 30, 60000);
    insertRecord("Peter Pan", 12, 20000);

    queryRecords("John Doe");
    queryRecords("Jane Doe");
    queryRecords("Peter Pan");

    return 0;
}