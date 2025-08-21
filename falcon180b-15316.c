//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LEN 50
#define MAX_AGE 120

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Record;

void createTable(Record table[MAX_RECORDS]) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        table[i].age = 0;
        strcpy(table[i].name, "");
    }
}

void addRecord(Record table[MAX_RECORDS], char* name, int age) {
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

void deleteRecord(Record table[MAX_RECORDS], char* name) {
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

void searchRecord(Record table[MAX_RECORDS], char* name) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(table[i].name, name) == 0) {
            printf("Age: %d\n", table[i].age);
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