//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold metadata information
typedef struct {
    char title[100];
    char artist[100];
    char album[100];
    int year;
    char genre[50];
    int duration; // duration in seconds
} Metadata;

// Function to extract metadata from a hypothetical file
void extractMetadata(const char *filename, Metadata *data) {
    // In a real scenario, this function would involve reading the actual file
    // For this example, we will just populate it with some dummy data

    // Surprise! Let's assign some random values
    strcpy(data->title, "The Surprising Song");
    strcpy(data->artist, "The Curious Band");
    strcpy(data->album, "Unexpected Melodies");
    data->year = 2023;
    strcpy(data->genre, "Experimental");
    data->duration = 240; // 4 minutes
}

// Function to print out metadata
void printMetadata(const Metadata *data) {
    printf("\n---- Metadata Extracted ----\n");
    printf("Title: %s\n", data->title);
    printf("Artist: %s\n", data->artist);
    printf("Album: %s\n", data->album);
    printf("Year: %d\n", data->year);
    printf("Genre: %s\n", data->genre);
    printf("Duration: %d seconds\n", data->duration);
    printf("-----------------------------\n");
}

// Function to simulate the extraction process
void simulateExtractionProcess(const char *filename) {
    Metadata data;
    printf("Surprise! Starting to extract metadata from file: %s\n", filename);
    
    // Simulating a delay in extraction
    for (int i = 0; i < 5; i++) {
        printf("Extracting");
        for (int j = 0; j <= i; j++) {
            printf(".");
            fflush(stdout);
        }
        printf("\r");
        fflush(stdout);
        struct timespec ts = {0, 500000000}; // 0.5 seconds
        nanosleep(&ts, NULL);
    }
    
    // Let's extract the metadata now!
    extractMetadata(filename, &data);
    printMetadata(&data);
    
    printf("Surprise! Metadata extraction complete.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    simulateExtractionProcess(filename);
    
    return EXIT_SUCCESS;
}