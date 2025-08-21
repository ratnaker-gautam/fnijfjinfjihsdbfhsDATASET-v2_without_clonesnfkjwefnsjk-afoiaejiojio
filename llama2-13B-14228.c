//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_RECORDS 10000
#define MAX_FEATURES 5

struct record {
    int age;
    int income;
    char gender[5];
    int education;
    int occupation[5];
};

struct dataset {
    int num_records;
    struct record records[MAX_RECORDS];
};

void generate_data(struct dataset *ds) {
    int i, j;

    // Generate some random data
    for (i = 0; i < MAX_RECORDS; i++) {
        struct record *rec = &ds->records[i];

        // Generate random age
        rec->age = (int)(random() % 50) + 18;

        // Generate random income
        rec->income = (int)(random() % 100000) + 20000;

        // Generate random gender
        rec->gender[0] = (char)(random() % 2) + 'M';

        // Generate random education
        rec->education = (int)(random() % 5) + 1;

        // Generate random occupation
        rec->occupation[0] = (char)(random() % 5) + 'A';

        // Generate random occupation
        rec->occupation[1] = (char)(random() % 5) + 'B';
    }
}

void print_data(struct dataset *ds) {
    int i;

    printf("Dataset:\n");
    for (i = 0; i < ds->num_records; i++) {
        struct record *rec = &ds->records[i];
        printf("Record %d:\n", i);
        printf("Age: %d\n", rec->age);
        printf("Income: %d\n", rec->income);
        printf("Gender: %c%c%c%c%c\n", rec->gender[0], rec->gender[1], rec->gender[2], rec->gender[3], rec->gender[4]);
        printf("Education: %d\n", rec->education);
        printf("Occupation: %c%c%c%c%c\n", rec->occupation[0], rec->occupation[1], rec->occupation[2], rec->occupation[3], rec->occupation[4]);
    }
}

int main() {
    struct dataset ds;

    // Generate some data
    generate_data(&ds);

    // Print the data
    print_data(&ds);

    return 0;
}