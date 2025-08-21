//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_ROWS 1000
#define MAX_COLS 10

// Structure to hold the data
struct customer {
    char name[20];
    char address[30];
    int age;
    double income;
};

// Function to read data from file
void readData(struct customer *data, int numRows, int numCols) {
    int i, j;
    FILE *file = fopen("customer_data.txt", "r");

    for (i = 0; i < numRows; i++) {
        for (j = 0; j < numCols; j++) {
            fscanf(file, "%19s%29s%d%lf", data[i].name, data[i].address, &data[i].age, &data[i].income);
        }
    }

    fclose(file);
}

// Function to calculate the average income
double calculateAverageIncome(struct customer *data, int numRows) {
    int i;
    double sumIncome = 0;

    for (i = 0; i < numRows; i++) {
        sumIncome += data[i].income;
    }

    return sumIncome / numRows;
}

int main() {
    struct customer data[MAX_ROWS];
    int numRows = 100;
    int numCols = 4;

    srand(time(NULL)); // seed the random number generator

    // Read data from file
    readData(data, numRows, numCols);

    // Calculate the average income
    double averageIncome = calculateAverageIncome(data, numRows);

    // Print the results
    printf("Average income: %lf\n", averageIncome);

    return 0;
}