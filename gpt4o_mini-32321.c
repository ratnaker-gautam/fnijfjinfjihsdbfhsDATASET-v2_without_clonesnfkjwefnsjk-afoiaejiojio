//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a scientific experiment
typedef struct {
    int id;
    char name[50];
    char date[12];
    char result[100];
} Experiment;

// Function to write experiments to a file
void writeExperimentsToFile(const char *filename, Experiment *experiments, int count) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }
    
    fwrite(experiments, sizeof(Experiment), count, file);
    fclose(file);
}

// Function to read experiments from a file
void readExperimentsFromFile(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file for reading");
        exit(EXIT_FAILURE);
    }
    
    Experiment experiment;
    printf("Experiments:\n");
    while (fread(&experiment, sizeof(Experiment), 1, file)) {
        printf("ID: %d\n", experiment.id);
        printf("Name: %s\n", experiment.name);
        printf("Date: %s\n", experiment.date);
        printf("Result: %s\n\n", experiment.result);
    }
    
    fclose(file);
}

// Function to create sample experiments
void createSampleExperiments(Experiment *experiments, int count) {
    for (int i = 0; i < count; i++) {
        experiments[i].id = i + 1;
        snprintf(experiments[i].name, sizeof(experiments[i].name), "Experiment %d", i + 1);
        snprintf(experiments[i].date, sizeof(experiments[i].date), "2023-10-%02d", i + 1);
        snprintf(experiments[i].result, sizeof(experiments[i].result), "Result of experiment %d", i + 1);
    }
}

int main() {
    const int experimentCount = 5;
    Experiment experiments[experimentCount];

    // Create sample experiments
    createSampleExperiments(experiments, experimentCount);

    // Write experiments to a binary file
    const char *filename = "experiments.dat";
    writeExperimentsToFile(filename, experiments, experimentCount);

    // Read experiments from the binary file
    readExperimentsFromFile(filename);

    return 0;
}