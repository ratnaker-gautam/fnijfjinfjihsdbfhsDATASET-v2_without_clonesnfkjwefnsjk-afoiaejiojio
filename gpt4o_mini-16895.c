//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold metadata information of a scientific dataset
typedef struct {
    char title[100];
    char author[50];
    char date[20];
    char description[255];
    int numSamples;
    float *dataSamples;
} Metadata;

// Function to initialize metadata
void initMetadata(Metadata *meta, const char *title, const char *author, const char *date, 
                  const char *description, int numSamples) {
    strncpy(meta->title, title, sizeof(meta->title) - 1);
    strncpy(meta->author, author, sizeof(meta->author) - 1);
    strncpy(meta->date, date, sizeof(meta->date) - 1);
    strncpy(meta->description, description, sizeof(meta->description) - 1);
    meta->numSamples = numSamples;
    meta->dataSamples = (float *)malloc(numSamples * sizeof(float));
    
    // Check for allocation success
    if (meta->dataSamples == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to free metadata memory
void freeMetadata(Metadata *meta) {
    free(meta->dataSamples);
    meta->dataSamples = NULL; // Avoid dangling pointer
}

// Function to display metadata information
void printMetadata(const Metadata *meta) {
    printf("Title: %s\n", meta->title);
    printf("Author: %s\n", meta->author);
    printf("Date: %s\n", meta->date);
    printf("Description: %s\n", meta->description);
    printf("Number of Samples: %d\n", meta->numSamples);
    
    printf("Data Samples:\n");
    for (int i = 0; i < meta->numSamples; i++) {
        printf("%.2f ", meta->dataSamples[i]);
    }
    printf("\n");
}

// Function to simulate data population
void populateDataSamples(Metadata *meta) {
    for (int i = 0; i < meta->numSamples; i++) {
        meta->dataSamples[i] = (float)(rand() % 100) / 10.0; // Random float values
    }
}

// App main function
int main() {
    Metadata meta;
    const char *title = "Effects of Climate Change on Marine Biology";
    const char *author = "Dr. Jane Doe";
    const char *date = "2023-09-15";
    const char *description = "This dataset contains random samples of marine biological responses to climate change.";
    int numSamples = 50; // Total number of samples
    
    // Initialize and populate metadata
    initMetadata(&meta, title, author, date, description, numSamples);
    
    // Populate data samples with random values for demonstration
    populateDataSamples(&meta);
    
    // Print metadata information
    printMetadata(&meta);
    
    // Free allocated resources
    freeMetadata(&meta);

    return EXIT_SUCCESS;
}