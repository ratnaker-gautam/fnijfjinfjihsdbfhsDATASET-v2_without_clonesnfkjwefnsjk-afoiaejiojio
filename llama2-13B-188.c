//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_RECORDS 10000
#define MAX_FEATURES 10

struct record {
    int age;
    char gender[2];
    int height;
    int weight;
    float IQ;
    char occupation[50];
};

struct feature {
    char name[20];
    int index;
};

struct dataset {
    int num_records;
    struct record records[MAX_RECORDS];
    struct feature features[MAX_FEATURES];
};

void generate_data(struct dataset *ds) {
    int i, j;
    for (i = 0; i < MAX_RECORDS; i++) {
        for (j = 0; j < MAX_FEATURES; j++) {
            ds->features[j].index = j;
            ds->records[i].age = (int)(rand() % 100) + 1;
            ds->records[i].gender[0] = 'M' + (rand() % 2);
            ds->records[i].height = (int)(rand() % 200) + 1;
            ds->records[i].weight = (int)(rand() % 100) + 1;
            ds->records[i].IQ = (float)(rand() % 100) + 1;
            strcpy(ds->records[i].occupation, "Student");
        }
    }
}

void print_data(struct dataset *ds) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        printf("%d, %c, %d, %d, %f, %s\n",
            ds->records[i].age,
            ds->records[i].gender,
            ds->records[i].height,
            ds->records[i].weight,
            ds->records[i].IQ,
            ds->records[i].occupation);
    }
}

int main() {
    struct dataset ds;
    generate_data(&ds);
    print_data(&ds);
    return 0;
}