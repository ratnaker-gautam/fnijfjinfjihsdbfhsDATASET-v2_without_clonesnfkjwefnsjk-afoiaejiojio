//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_RECORDS 10000
#define MAX_FEATURES 10

// Structure to store a single record
typedef struct {
    int age;
    int income;
    char gender[10];
} record_t;

// Function to generate random records
void generate_records(record_t *records, int num_records) {
    int i, j;

    for (i = 0; i < num_records; i++) {
        // Generate random age and income
        records[i].age = rand() % 100;
        records[i].income = rand() % 10000;

        // Generate random gender (either "Male" or "Female")
        for (j = 0; j < 10; j++) {
            if (rand() % 2 == 0) {
                strcpy(records[i].gender, "Male");
                break;
            } else {
                strcpy(records[i].gender, "Female");
            }
        }
    }
}

// Function to calculate the average income for each gender
void calculate_avg_income(record_t *records, int num_records) {
    int i, j;
    int male_income = 0, female_income = 0;

    for (i = 0; i < num_records; i++) {
        if (strcmp(records[i].gender, "Male") == 0) {
            male_income += records[i].income;
        } else {
            female_income += records[i].income;
        }
    }

    printf("Average income for Male: %d\n", male_income / num_records);
    printf("Average income for Female: %d\n", female_income / num_records);
}

int main() {
    record_t records[MAX_RECORDS];
    int num_records = 0;

    // Generate random records
    generate_records(records, MAX_RECORDS);

    // Calculate the average income for each gender
    calculate_avg_income(records, num_records);

    return 0;
}