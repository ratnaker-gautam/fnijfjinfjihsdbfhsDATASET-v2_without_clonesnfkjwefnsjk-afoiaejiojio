//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define MAX_RECORDS 1000
#define MAX_ATTRIBUTES 5

struct record {
    int age;
    char gender[5];
    float income;
    char education[5];
    int num_children;
};

struct dataset {
    int num_records;
    struct record records[MAX_RECORDS];
};

// Function to generate a random dataset
void generate_dataset(struct dataset *ds) {
    int i, j;

    // Generate random data for each record
    for (i = 0; i < MAX_RECORDS; i++) {
        ds->records[i].age = (int)(rand() % 50 + 1);
        ds->records[i].gender[0] = 'M' + (int)(rand() % 2);
        ds->records[i].income = (float)(rand() % 10000 + 1);
        ds->records[i].education[0] = 'H' + (int)(rand() % 3);
        ds->records[i].num_children = (int)(rand() % 3 + 1);
    }

    // Set the number of records in the dataset
    ds->num_records = MAX_RECORDS;
}

// Function to print the dataset
void print_dataset(struct dataset *ds) {
    int i;

    printf("Dataset (%d records):\n", ds->num_records);

    for (i = 0; i < ds->num_records; i++) {
        printf("Record %d: Age: %d, Gender: %s, Income: %f, Education: %s, Num Children: %d\n",
               i, ds->records[i].age, ds->records[i].gender, ds->records[i].income, ds->records[i].education, ds->records[i].num_children);
    }
}

int main() {
    struct dataset ds;

    // Generate a random dataset
    generate_dataset(&ds);

    // Print the dataset
    print_dataset(&ds);

    return 0;
}