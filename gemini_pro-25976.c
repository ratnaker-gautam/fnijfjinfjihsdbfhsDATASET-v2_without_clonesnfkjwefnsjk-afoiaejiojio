//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct data {
    int age;
    char gender;
    int income;
    bool owns_car;
} data;

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of data
    data data[1000];

    // Generate random data
    for (int i = 0; i < 1000; i++) {
        data[i].age = rand() % 100;
        data[i].gender = rand() % 2 == 0 ? 'M' : 'F';
        data[i].income = rand() % 100000;
        data[i].owns_car = rand() % 2 == 0;
    }

    // Print the data
    for (int i = 0; i < 1000; i++) {
        printf("Age: %d, Gender: %c, Income: %d, Owns Car: %s\n",
               data[i].age, data[i].gender, data[i].income,
               data[i].owns_car ? "Yes" : "No");
    }

    // Find the average age of the data
    int average_age = 0;
    for (int i = 0; i < 1000; i++) {
        average_age += data[i].age;
    }
    average_age /= 1000;

    // Print the average age
    printf("Average age: %d\n", average_age);

    // Find the percentage of data that owns a car
    double percentage_owns_car = 0;
    for (int i = 0; i < 1000; i++) {
        if (data[i].owns_car) {
            percentage_owns_car++;
        }
    }
    percentage_owns_car /= 1000;

    // Print the percentage of data that owns a car
    printf("Percentage of data that owns a car: %.2f%%\n", percentage_owns_car * 100);

    return 0;
}