//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 100
#define MAX_NAME_LEN 50
#define MAX_AGE_LEN 3

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Record;

void createTable(Record table[]) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        table[i].age = 0;
        strcpy(table[i].name, "");
    }
}

void addRecord(Record table[], char* name, int age) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (table[i].age == 0) {
            strcpy(table[i].name, name);
            table[i].age = age;
            return;
        }
    }
    printf("Table is full.\n");
}

void deleteRecord(Record table[], char* name) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(table[i].name, name) == 0) {
            table[i].age = 0;
            strcpy(table[i].name, "");
            return;
        }
    }
    printf("Record not found.\n");
}

void searchRecord(Record table[], char* name) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(table[i].name, name) == 0) {
            printf("Name: %s\nAge: %d\n", table[i].name, table[i].age);
            return;
        }
    }
    printf("Record not found.\n");
}

int main() {
    Record table[MAX_RECORDS];
    createTable(table);

    addRecord(table, "John", 25);
    addRecord(table, "Jane", 30);

    searchRecord(table, "John");
    searchRecord(table, "Jane");

    deleteRecord(table, "John");

    searchRecord(table, "John");

    return 0;
}