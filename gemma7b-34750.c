//Gemma-7B DATASET v1.0 Category: Database querying ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_RECORDS 100

typedef struct Record {
    char name[50];
    int age;
    double salary;
} Record;

Record records[MAX_RECORDS];

void insertRecord(char *name, int age, double salary) {
    int i = 0;
    for (; i < MAX_RECORDS && records[i].name[0] != '\0'; i++) {}
    records[i].name[0] = '\0';
    strcpy(records[i].name, name);
    records[i].age = age;
    records[i].salary = salary;
}

int findRecord(char *name) {
    int i = 0;
    for (; i < MAX_RECORDS && records[i].name[0] != '\0'; i++) {
        if (strcmp(records[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    insertRecord("Ken Thompson", 72, 100000);
    insertRecord("Dennis Ritchie", 78, 200000);
    insertRecord("Steve Jobs", 56, 300000);

    int index = findRecord("Ken Thompson");
    if (index != -1) {
        printf("Name: %s\n", records[index].name);
        printf("Age: %d\n", records[index].age);
        printf("Salary: %f\n", records[index].salary);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}