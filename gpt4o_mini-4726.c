//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define NAME_SIZE 50

typedef struct {
    char name[NAME_SIZE];
    float value;
} DataEntry;

typedef struct {
    DataEntry entries[MAX_SIZE];
    int size;
} DataSet;

void initializeDataSet(DataSet *dataSet) {
    dataSet->size = 0;
}

int addDataEntry(DataSet *dataSet, const char *name, float value) {
    if (dataSet->size >= MAX_SIZE) {
        printf("Data set is full!\n");
        return -1;
    }

    strncpy(dataSet->entries[dataSet->size].name, name, NAME_SIZE);
    dataSet->entries[dataSet->size].value = value;
    dataSet->size++;
    return 0;
}

void printDataSet(const DataSet *dataSet) {
    printf("DataSet Entries:\n");
    for (int i = 0; i < dataSet->size; i++) {
        printf("Entry %d: Name: %s, Value: %.2f\n", i + 1, dataSet->entries[i].name, dataSet->entries[i].value);
    }
    printf("\n");
}

float calculateAverageValue(const DataSet *dataSet) {
    if (dataSet->size == 0) {
        printf("No data available to calculate average.\n");
        return 0;
    }

    float sum = 0;
    for (int i = 0; i < dataSet->size; i++) {
        sum += dataSet->entries[i].value;
    }
    return sum / dataSet->size;
}

void findMaxDataEntry(const DataSet *dataSet) {
    if (dataSet->size == 0) {
        printf("No data available to find maximum.\n");
        return;
    }
    
    DataEntry maxEntry = dataSet->entries[0];
    for (int i = 1; i < dataSet->size; i++) {
        if (dataSet->entries[i].value > maxEntry.value) {
            maxEntry = dataSet->entries[i];
        }
    }
    printf("Max Entry: Name: %s, Value: %.2f\n\n", maxEntry.name, maxEntry.value);
}

void findMinDataEntry(const DataSet *dataSet) {
    if (dataSet->size == 0) {
        printf("No data available to find minimum.\n");
        return;
    }
    
    DataEntry minEntry = dataSet->entries[0];
    for (int i = 1; i < dataSet->size; i++) {
        if (dataSet->entries[i].value < minEntry.value) {
            minEntry = dataSet->entries[i];
        }
    }
    printf("Min Entry: Name: %s, Value: %.2f\n\n", minEntry.name, minEntry.value);
}

int main() {
    DataSet myDataSet;
    initializeDataSet(&myDataSet);

    addDataEntry(&myDataSet, "Entry1", 10.0);
    addDataEntry(&myDataSet, "Entry2", 20.5);
    addDataEntry(&myDataSet, "Entry3", 5.5);
    addDataEntry(&myDataSet, "Entry4", 12.0);
    addDataEntry(&myDataSet, "Entry5", 15.0);

    printDataSet(&myDataSet);

    float average = calculateAverageValue(&myDataSet);
    printf("Average Value: %.2f\n\n", average);

    findMaxDataEntry(&myDataSet);
    findMinDataEntry(&myDataSet);

    return 0;
}