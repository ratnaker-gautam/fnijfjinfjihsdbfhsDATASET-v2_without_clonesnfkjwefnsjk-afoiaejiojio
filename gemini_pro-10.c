//GEMINI-pro DATASET v1.0 Category: File handling ; Style: scientific
// Objective: To simulate a scientific experiment involving data collection, analysis, and visualization.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define constants
#define DATA_POINTS 1000
#define EXPERIMENT_TIME 100
#define SAMPLING_RATE 10

// Define data structures
typedef struct {
    double time;
    double value;
} DataPoint;

DataPoint data[DATA_POINTS];

// Function to generate random data
void generateData() {
    srand(time(NULL));
    for (int i = 0; i < DATA_POINTS; i++) {
        data[i].time = (double)i / SAMPLING_RATE;
        data[i].value = 10 * sin(2 * M_PI * 0.5 * data[i].time) + 5 * rand() / (double)RAND_MAX;
    }
}

// Function to analyze data
void analyzeData() {
    double mean = 0, variance = 0;
    for (int i = 0; i < DATA_POINTS; i++) {
        mean += data[i].value;
    }
    mean /= DATA_POINTS;
    
    for (int i = 0; i < DATA_POINTS; i++) {
        variance += pow(data[i].value - mean, 2);
    }
    variance /= DATA_POINTS;
    
    printf("Mean: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
}

// Function to visualize data
void visualizeData() {
    FILE *fp = fopen("data.txt", "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }
    
    for (int i = 0; i < DATA_POINTS; i++) {
        fprintf(fp, "%.2f %.2f\n", data[i].time, data[i].value);
    }
    
    fclose(fp);
    
    system("gnuplot data.txt");
}

// Main function
int main() {
    generateData();
    analyzeData();
    visualizeData();
    return 0;
}