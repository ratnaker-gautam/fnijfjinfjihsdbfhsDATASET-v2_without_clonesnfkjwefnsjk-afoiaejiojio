//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_LEADS 4
#define MAX_LENGTH 256

// Struct to hold a lead's information
typedef struct {
    int lead_number;
    char details[MAX_LENGTH];
} Lead;

// Thread function to investigate a lead
void* investigate_lead(void* arg) {
    Lead* lead = (Lead*)arg;
    printf("Detective Holmes is investigating lead %d: %s\n", 
        lead->lead_number, lead->details);
    
    // Simulate the investigation taking some time
    sleep(rand() % 4 + 1);

    // Upon "solving," return a fake result
    char* result = (char*) malloc(MAX_LENGTH);
    sprintf(result, "Lead %d investigated successfully!", lead->lead_number);
    return result;
}

int main() {
    pthread_t threads[NUM_LEADS];
    Lead leads[NUM_LEADS];
    char* results[NUM_LEADS];
    
    // Setup the leads of investigation
    snprintf(leads[0].details, MAX_LENGTH, "The butler's suspicious activity.");
    snprintf(leads[1].details, MAX_LENGTH, "A shadowy figure seen at the gala.");
    snprintf(leads[2].details, MAX_LENGTH, "A stolen key from the museum.");
    snprintf(leads[3].details, MAX_LENGTH, "The jester at the queen's court.");

    printf("Sherlock Holmes is on the case!\n");
    
    // Create threads for each lead
    for (int i = 0; i < NUM_LEADS; i++) {
        leads[i].lead_number = i + 1;
        if (pthread_create(&threads[i], NULL, investigate_lead, &leads[i]) != 0) {
            fprintf(stderr, "Error creating thread for lead %d\n", i + 1);
            return 1;
        }
    }

    // Collect results from each investigation
    for (int i = 0; i < NUM_LEADS; i++) {
        void* result;
        pthread_join(threads[i], &result);
        results[i] = (char*)result; // Store the result
        printf("Result from lead %d: %s\n", i + 1, results[i]);
        free(result);
    }

    printf("All leads investigated. Time to solve the case!\n");
    
    // Here is where Sherlock Holmes would analyze the results
    // Since it’s a simulated case, we won't implement actual logic to
    // deduce results.

    return 0;
}