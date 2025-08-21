//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 1000

// Define the structure of a record in the database
typedef struct {
    int id;
    char name[50];
    int age;
    float salary;
} Record;

// Initialize the database with random records
void init_database(Record* records) {
    srand(time(NULL));

    for (int i = 0; i < MAX_RECORDS; i++) {
        records[i].id = i + 1;
        sprintf(records[i].name, "Name %d", i + 1);
        records[i].age = rand() % 100;
        records[i].salary = rand() % 1000;
    }
}

// Print a record from the database
void print_record(const Record* record) {
    printf("ID: %d\n", record->id);
    printf("Name: %s\n", record->name);
    printf("Age: %d\n", record->age);
    printf("Salary: $%.2f\n\n", record->salary);
}

// Sort the database by age in ascending order
void sort_by_age(Record* records) {
    for (int i = 0; i < MAX_RECORDS - 1; i++) {
        for (int j = i + 1; j < MAX_RECORDS; j++) {
            if (records[j].age < records[i].age) {
                // Swap the records
                Record temp = records[i];
                records[i] = records[j];
                records[j] = temp;
            }
        }
    }
}

// Calculate the average salary of all records in the database
float calculate_average_salary(const Record* records) {
    float sum = 0;

    for (int i = 0; i < MAX_RECORDS; i++) {
        sum += records[i].salary;
    }

    return sum / MAX_RECORDS;
}

int main() {
    // Initialize the database with random records
    Record database[MAX_RECORDS];
    init_database(database);

    // Print the first record in the database
    print_record(&database[0]);

    // Sort the database by age in ascending order
    sort_by_age(database);

    // Print the first record in the sorted database
    print_record(&database[0]);

    // Calculate the average salary of all records in the database
    float average_salary = calculate_average_salary(database);
    printf("Average salary: $%.2f\n", average_salary);

    return 0;
}