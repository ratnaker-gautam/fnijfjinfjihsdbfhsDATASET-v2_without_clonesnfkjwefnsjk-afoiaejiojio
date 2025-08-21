//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define DATABASE_SIZE 10000
#define MAX_RECORDS 500

// Structure to store a single record
typedef struct {
    int age;
    int income;
    char gender[10];
} record_t;

// Function to generate random records
void generate_records(record_t *records, int num_records) {
    int i;
    for (i = 0; i < num_records; i++) {
        records[i].age = (int)(rand() % 100) + 1;
        records[i].income = (int)(rand() % 10000) + 1;
        strcpy(records[i].gender, "Male");
    }
}

// Function to mine data
void mine_data(record_t *records, int num_records) {
    int i, j;
    for (i = 0; i < num_records; i++) {
        for (j = i + 1; j < num_records; j++) {
            if (records[i].age == records[j].age && records[i].income == records[j].income) {
                printf("Duplicate record found: age = %d, income = %d\n", records[i].age, records[i].income);
            }
        }
    }
}

int main() {
    record_t records[MAX_RECORDS];
    int num_records = 0;

    // Generate random records
    generate_records(records, DATABASE_SIZE);

    // Mine data
    mine_data(records, DATABASE_SIZE);

    return 0;
}