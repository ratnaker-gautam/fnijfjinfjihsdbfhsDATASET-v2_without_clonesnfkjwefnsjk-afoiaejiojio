//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_RECORDS 1000
#define MAX_FEATURES 10

// Structure to hold a single record
typedef struct {
    int id;
    double features[MAX_FEATURES];
} record_t;

// Array to hold all records
record_t records[MAX_RECORDS];

// Function to load records from a file
void load_records(const char* file_name) {
    int i, j;
    FILE* file = fopen(file_name, "r");
    
    // Check if file open failed
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }
    
    // Read records from file
    for (i = 0; i < MAX_RECORDS; i++) {
        // Read id and features from file
        fscanf(file, "%d %lg %lg %lg %lg %lg", &records[i].id, &records[i].features[0], &records[i].features[1], &records[i].features[2], &records[i].features[3]);
        
        // Check if record read failed
        if (feof(file)) {
            break;
        }
    }
    
    // Close file
    fclose(file);
}

// Function to calculate similarity between two records
double calculate_similarity(record_t* record1, record_t* record2) {
    int i;
    double similarity = 0;
    
    // Calculate similarity between features
    for (i = 0; i < MAX_FEATURES; i++) {
        similarity += pow(record1->features[i] - record2->features[i], 2);
    }
    
    // Calculate average similarity
    similarity /= MAX_FEATURES;
    
    return similarity;
}

// Function to find similar records
void find_similar_records(record_t* records, int record_count, double threshold) {
    int i, j;
    double similarity;
    
    // Initialize array to hold similar records
    record_t** similar_records = calloc(record_count, sizeof(record_t*));
    
    // Loop through all records
    for (i = 0; i < record_count; i++) {
        // Calculate similarity between current record and all other records
        for (j = i + 1; j < record_count; j++) {
            similarity = calculate_similarity(records + i, records + j);
            
            // Check if similarity is above threshold
            if (similarity > threshold) {
                // Add record to array of similar records
                similar_records[i] = records + j;
            }
        }
    }
    
    // Print similar records
    for (i = 0; i < record_count; i++) {
        if (similar_records[i] != NULL) {
            printf("Record %d is similar to record %d with similarity %f\n", records[i].id, similar_records[i]->id, similarity);
        }
    }
    
    // Free memory
    free(similar_records);
}

int main() {
    // Load records from file
    load_records("records.dat");
    
    // Calculate similarity between all records
    find_similar_records(records, MAX_RECORDS, 0.7);
    
    return 0;
}