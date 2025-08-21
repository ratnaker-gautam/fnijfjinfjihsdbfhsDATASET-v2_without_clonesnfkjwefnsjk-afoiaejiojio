//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function prototypes
void printCurrentTime();
double calculateSquareRoot(double number);
double calculatePower(double base, int exp);
void generateRandomNumbers(int count);
void calculateStatistics(double *numbers, int count);
void printHistogram(double *numbers, int count);

#define MAX_NUMBERS 100

int main() {
    printCurrentTime();

    srand(time(0)); // Seed randomness
    int randomCount = rand() % (MAX_NUMBERS - 10) + 10; // Random count between 10 to MAX_NUMBERS
    printf("Generating %d random numbers:\n", randomCount);
    
    double randomNumbers[MAX_NUMBERS];
    generateRandomNumbers(randomCount);

    calculateStatistics(randomNumbers, randomCount);
    printHistogram(randomNumbers, randomCount);

    return 0;
}

void printCurrentTime() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    
    printf("Current date and time: %s", asctime(t));
}

double calculateSquareRoot(double number) {
    return sqrt(number);
}

double calculatePower(double base, int exp) {
    return pow(base, exp);
}

void generateRandomNumbers(int count) {
    double randomNumbers[MAX_NUMBERS];
    
    for (int i = 0; i < count; i++) {
        randomNumbers[i] = (double)(rand() % 100) + ((double)(rand() % 100) / 100.0); // Random numbers between 0.0 and 99.99
        printf("%.2f ", randomNumbers[i]);
    }
    printf("\n");
}

void calculateStatistics(double *numbers, int count) {
    double sum = 0, mean, stddev = 0;

    // Calculate sum
    for (int i = 0; i < count; i++) {
        sum += numbers[i];
    }
    mean = sum / count;

    // Calculate standard deviation
    for (int i = 0; i < count; i++) {
        stddev += pow(numbers[i] - mean, 2);
    }
    stddev = sqrt(stddev / count);

    printf("Mean: %.2f\n", mean);
    printf("Standard Deviation: %.2f\n", stddev);
}

void printHistogram(double *numbers, int count) {
    int histogram[10] = {0};
    
    for (int i = 0; i < count; i++) {
        if (numbers[i] < 10) histogram[0]++;
        else if (numbers[i] < 20) histogram[1]++;
        else if (numbers[i] < 30) histogram[2]++;
        else if (numbers[i] < 40) histogram[3]++;
        else if (numbers[i] < 50) histogram[4]++;
        else if (numbers[i] < 60) histogram[5]++;
        else if (numbers[i] < 70) histogram[6]++;
        else if (numbers[i] < 80) histogram[7]++;
        else if (numbers[i] < 90) histogram[8]++;
        else histogram[9]++;
    }

    printf("Histogram:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d0 - %d9: ", i, i);
        for (int j = 0; j < histogram[i]; j++) {
            printf("*");
        }
        printf("\n");
    }
}