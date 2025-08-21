//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STR_LEN 100
#define MAX_NUM_RECORDS 1000

// Structure to store a single record
typedef struct {
    char name[MAX_STR_LEN];
    int age;
} record_t;

// Function to generate random records
void generate_records(record_t *records, int num_records) {
    srand(time(NULL));
    for (int i = 0; i < num_records; i++) {
        records[i].name[0] = 'A' + (rand() % 26);
        records[i].age = rand() % 100;
    }
}

// Function to mine data
void mine_data(record_t *records, int num_records) {
    int i, j;
    for (i = 0; i < num_records; i++) {
        for (j = i + 1; j < num_records; j++) {
            if (strcmp(records[i].name, records[j].name) == 0) {
                printf("Oh my gosh! I found a duplicate record!\n");
                break;
            }
        }
        if (j == num_records) {
            printf("Record %d: %s, age %d\n", i, records[i].name, records[i].age);
        }
    }
}

int main() {
    record_t records[MAX_NUM_RECORDS];
    int num_records = 5;

    // Generate random records
    generate_records(records, num_records);

    // Mine data
    mine_data(records, num_records);

    return 0;
}