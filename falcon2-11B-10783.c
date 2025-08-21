//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLUMNS 3

typedef struct {
    char name[100];
    int age;
    float salary;
} Person;

typedef struct {
    int id;
    char name[100];
    int age;
    float salary;
} Record;

int main() {
    // Create an array of Person structs
    Person* persons = malloc(MAX_ROWS * sizeof(Person));
    if (persons == NULL) {
        printf("Error allocating memory for persons.\n");
        return 1;
    }

    // Initialize the array with some sample data
    for (int i = 0; i < MAX_ROWS; i++) {
        persons[i].name[0] = 'A';
        persons[i].age = i + 1;
        persons[i].salary = 1000 + (i * 1000);
    }

    // Create an array of Record structs
    Record* records = malloc(MAX_ROWS * sizeof(Record));
    if (records == NULL) {
        printf("Error allocating memory for records.\n");
        return 1;
    }

    // Initialize the array with some sample data
    for (int i = 0; i < MAX_ROWS; i++) {
        strcpy(records[i].name, persons[i].name);
        records[i].age = persons[i].age;
        records[i].salary = persons[i].salary;
        records[i].id = i + 1;
    }

    // Print the records
    printf("Records:\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        printf("ID: %d, Name: %s, Age: %d, Salary: %.2f\n", records[i].id, records[i].name, records[i].age, records[i].salary);
    }

    // Free the memory
    free(persons);
    free(records);

    return 0;
}