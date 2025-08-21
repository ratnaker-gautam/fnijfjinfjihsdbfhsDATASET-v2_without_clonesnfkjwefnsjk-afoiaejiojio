//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_RECORDS 10
#define FIELD_SIZE 50

typedef struct {
    char name[FIELD_SIZE];
    int age;
    float height;
} Record;

Record database[MAX_RECORDS];
int recordsCount = 0;

void addRecord(const char *name, int age, float height) {
    if (recordsCount < MAX_RECORDS) {
        strcpy(database[recordsCount].name, name);
        database[recordsCount].age = age;
        database[recordsCount].height = height;
        recordsCount++;
    } else {
        printf("Database is full!\n");
    }
}

void searchRecord(const char *name) {
    for (int i = 0; i < recordsCount; i++) {
        if (strcmp(database[i].name, name) == 0) {
            printf("Record found:\n");
            printf("Name: %s\n", database[i].name);
            printf("Age: %d\n", database[i].age);
            printf("Height: %.2f\n", database[i].height);
            return;
        }
    }
    printf("Record not found!\n");
}

int main() {
    addRecord("John Doe", 30, 1.80);
    addRecord("Jane Doe", 25, 1.65);
    addRecord("Bob Smith", 45, 1.90);
    addRecord("Alice Johnson", 35, 1.70);

    searchRecord("John Doe");
    searchRecord("Bob Smith");
    searchRecord("Sarah Brown");

    return 0;
}