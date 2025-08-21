//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_ENTRIES 100

typedef struct {
    char name[50];
    double value;
} DataPoint;

void writeDataToFile(const char *filename, DataPoint dataPoints[], int count) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%.2f\n", dataPoints[i].name, dataPoints[i].value);
    }

    fclose(file);
}

int readDataFromFile(const char *filename, DataPoint dataPoints[]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for reading: %s\n", filename);
        return 0;
    }

    int count = 0;
    while (fgets(dataPoints[count].name, sizeof(dataPoints[count].name), file) != NULL && count < MAX_ENTRIES) {
        char *token = strtok(dataPoints[count].name, ",");
        if (token != NULL) {
            strcpy(dataPoints[count].name, token);
            
            token = strtok(NULL, ",");
            if (token != NULL) {
                dataPoints[count].value = atof(token);
                count++;
            }
        }
    }

    fclose(file);
    return count;
}

void printData(DataPoint dataPoints[], int count) {
    printf("Data Points:\n");
    printf("Name\t\tValue\n");
    printf("---------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%.2f\n", dataPoints[i].name, dataPoints[i].value);
    }
}

double computeAverageValue(DataPoint dataPoints[], int count) {
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += dataPoints[i].value;
    }
    return sum / count;
}

void sortData(DataPoint dataPoints[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (dataPoints[j].value > dataPoints[j + 1].value) {
                DataPoint temp = dataPoints[j];
                dataPoints[j] = dataPoints[j + 1];
                dataPoints[j + 1] = temp;
            }
        }
    }
}

int main() {
    DataPoint dataPoints[MAX_ENTRIES];
    int count = 0;

    // Manually adding data points for demonstration
    strcpy(dataPoints[count].name, "Temperature");
    dataPoints[count].value = 23.5; count++;
    strcpy(dataPoints[count].name, "Pressure");
    dataPoints[count].value = 1013.25; count++;
    strcpy(dataPoints[count].name, "Humidity");
    dataPoints[count].value = 45.0; count++;
    
    const char *filename = "datapoints.csv";
    writeDataToFile(filename, dataPoints, count);

    // Reading data from file
    DataPoint fileDataPoints[MAX_ENTRIES];
    int fileCount = readDataFromFile(filename, fileDataPoints);

    // Displaying data from file
    printData(fileDataPoints, fileCount);

    // Calculating average value
    double average = computeAverageValue(fileDataPoints, fileCount);
    printf("Average Value: %.2f\n", average);

    // Sorting data points by value
    sortData(fileDataPoints, fileCount);
    printf("Sorted Data Points:\n");
    printData(fileDataPoints, fileCount);

    return 0;
}