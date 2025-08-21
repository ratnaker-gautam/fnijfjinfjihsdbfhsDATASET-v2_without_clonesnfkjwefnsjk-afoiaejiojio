//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_RECORDS 1000
#define MAX_FEATURES 5

struct record {
    int age;
    char gender[2];
    int income;
    char education[2];
    int num_children;
};

struct dataset {
    int num_records;
    struct record records[MAX_RECORDS];
};

// Function to generate a random dataset
void generate_dataset(struct dataset *ds) {
    int i, j;
    for (i = 0; i < MAX_RECORDS; i++) {
        for (j = 0; j < MAX_FEATURES; j++) {
            ds->records[i].age = (i % 2 == 0) ? 25 + (rand() % 10) : 35 + (rand() % 10);
            ds->records[i].gender[0] = 'M' + (rand() % 2);
            ds->records[i].income = (rand() % 10000) + 5000;
            ds->records[i].education[0] = 'H' + (rand() % 2);
            ds->records[i].num_children = (rand() % 3) + 1;
        }
    }
    ds->num_records = MAX_RECORDS;
}

// Function to print the dataset
void print_dataset(struct dataset *ds) {
    int i;
    for (i = 0; i < ds->num_records; i++) {
        printf("Record %d: Age: %d, Gender: %c%c, Income: %d, Education: %c%c, Num Children: %d\n",
            i,
            ds->records[i].age,
            ds->records[i].gender[0],
            ds->records[i].gender[1],
            ds->records[i].income,
            ds->records[i].education[0],
            ds->records[i].education[1],
            ds->records[i].num_children);
    }
}

int main() {
    struct dataset ds;
    generate_dataset(&ds);
    print_dataset(&ds);
    return 0;
}