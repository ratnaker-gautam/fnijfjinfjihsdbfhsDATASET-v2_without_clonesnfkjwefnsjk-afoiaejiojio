//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT 100
#define MAX_DATA 1000
#define THRESHOLD 0.5

typedef struct {
    char text[MAX_INPUT];
    double value;
} DataPoint;

DataPoint dataset[MAX_DATA];
int dataCount = 0;

void loadData(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: File not found!\n");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(dataset[dataCount].text, MAX_INPUT, file) != NULL && dataCount < MAX_DATA) {
        dataset[dataCount].value = atof(strchr(dataset[dataCount].text, ',') + 1);
        dataset[dataCount].text[strchr(dataset[dataCount].text, ',') - dataset[dataCount].text] = '\0';
        dataCount++;
    }
    fclose(file);
}

void displayData() {
    printf("Displaying Data:\n");
    for (int i = 0; i < dataCount; i++) {
        printf("%d: %s - %.2f\n", i + 1, dataset[i].text, dataset[i].value);
    }
}

double calculateAverage() {
    double sum = 0;
    for (int i = 0; i < dataCount; i++) {
        sum += dataset[i].value;
    }
    return sum / dataCount;
}

void findOutliers() {
    double mean = calculateAverage();
    double variance = 0;

    for (int i = 0; i < dataCount; i++) {
        variance += pow(dataset[i].value - mean, 2);
    }
    variance /= dataCount;

    double stddev = sqrt(variance);

    printf("Outliers detected:\n");
    for (int i = 0; i < dataCount; i++) {
        if (fabs(dataset[i].value - mean) > THRESHOLD * stddev) {
            printf("Outlier: %s - %.2f\n", dataset[i].text, dataset[i].value);
        }
    }
}

void filterData(double cutoff) {
    printf("Filtered Data:\n");
    for (int i = 0; i < dataCount; i++) {
        if (dataset[i].value > cutoff) {
            printf("%s - %.2f\n", dataset[i].text, dataset[i].value);
        }
    }
}

void saveFilteredData(const char *filename, double cutoff) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file for writing!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < dataCount; i++) {
        if (dataset[i].value > cutoff) {
            fprintf(file, "%s,%.2f\n", dataset[i].text, dataset[i].value);
        }
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <datafile.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    loadData(argv[1]);
    displayData();
    findOutliers();
    
    double cutoff;
    printf("Enter cutoff value for filtering: ");
    scanf("%lf", &cutoff);
    
    filterData(cutoff);
    char outputFile[MAX_INPUT];
    printf("Enter output filename for filtered data: ");
    scanf("%s", outputFile);
    saveFilteredData(outputFile, cutoff);

    return EXIT_SUCCESS;
}