//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_RECORDS 10000
#define MAX_FEATURES 10

// Structure to hold a single record
typedef struct {
    int age;
    int income;
    char gender[5];
    char education[10];
    int num_children;
} record_t;

// Array to hold the records
record_t records[MAX_RECORDS];

// Function to load the data from a file
void load_data(const char* file_name) {
    int i = 0;
    FILE* file = fopen(file_name, "r");

    if (file == NULL) {
        printf("Error opening file %s\n", file_name);
        return;
    }

    while (i < MAX_RECORDS) {
        fscanf(file, "%d%*c%d%*c%d%*c", &records[i].age, &records[i].income, records[i].gender, records[i].education, &records[i].num_children);

        if (feof(file)) {
            break;
        }

        i++;
    }

    fclose(file);
}

// Function to calculate the mean and standard deviation of each feature
void calculate_stats(void) {
    int i;
    double mean[MAX_FEATURES];
    double stddev[MAX_FEATURES];

    for (i = 0; i < MAX_FEATURES; i++) {
        mean[i] = 0;
        stddev[i] = 0;
    }

    for (i = 0; i < MAX_RECORDS; i++) {
        mean[0] += records[i].age;
        mean[1] += records[i].income;
        mean[2] += strlen(records[i].gender);
        mean[3] += strlen(records[i].education);
        mean[4] += records[i].num_children;

        stddev[0] += pow(records[i].age - mean[0], 2);
        stddev[1] += pow(records[i].income - mean[1], 2);
        stddev[2] += pow(strlen(records[i].gender) - mean[2], 2);
        stddev[3] += pow(strlen(records[i].education) - mean[3], 2);
        stddev[4] += pow(records[i].num_children - mean[4], 2);
    }

    for (i = 0; i < MAX_FEATURES; i++) {
        mean[i] /= MAX_RECORDS;
        stddev[i] = sqrt(stddev[i] / MAX_RECORDS);
    }

    printf("Mean and standard deviation of features:\n");
    printf("Age: %f +/- %f\n", mean[0], stddev[0]);
    printf("Income: %f +/- %f\n", mean[1], stddev[1]);
    printf("Gender: %f +/- %f\n", mean[2], stddev[2]);
    printf("Education: %f +/- %f\n", mean[3], stddev[3]);
    printf("Num children: %f +/- %f\n", mean[4], stddev[4]);
}

int main(int argc, char** argv) {
    srand(time(NULL));

    // Load the data from a file
    load_data("data.txt");

    // Calculate the mean and standard deviation of each feature
    calculate_stats();

    return 0;
}