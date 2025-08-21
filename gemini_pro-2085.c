//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
    int age;
    char gender;
    int income;
    int education;
} Person;

int main() {
    // Load the data into an array of Person structs
    Person people[] = {
        {25, 'M', 50000, 16},
        {30, 'F', 60000, 16},
        {35, 'M', 70000, 12},
        {40, 'F', 80000, 16},
        {45, 'M', 90000, 12},
        {50, 'F', 100000, 16},
        {55, 'M', 110000, 12},
        {60, 'F', 120000, 16},
        {65, 'M', 130000, 12},
        {70, 'F', 140000, 16},
    };

    // Calculate the mean and standard deviation of each attribute
    int age_mean = 0, income_mean = 0, education_mean = 0;
    for (int i = 0; i < 10; i++) {
        age_mean += people[i].age;
        income_mean += people[i].income;
        education_mean += people[i].education;
    }
    age_mean /= 10;
    income_mean /= 10;
    education_mean /= 10;

    int age_stddev = 0, income_stddev = 0, education_stddev = 0;
    for (int i = 0; i < 10; i++) {
        age_stddev += pow(people[i].age - age_mean, 2);
        income_stddev += pow(people[i].income - income_mean, 2);
        education_stddev += pow(people[i].education - education_mean, 2);
    }
    age_stddev = sqrt(age_stddev / 10);
    income_stddev = sqrt(income_stddev / 10);
    education_stddev = sqrt(education_stddev / 10);

    // Print the results
    printf("Mean age: %.2f\n", age_mean);
    printf("Standard deviation of age: %.2f\n", age_stddev);
    printf("Mean income: %.2f\n", income_mean);
    printf("Standard deviation of income: %.2f\n", income_stddev);
    printf("Mean education: %.2f\n", education_mean);
    printf("Standard deviation of education: %.2f\n", education_stddev);

    return 0;
}