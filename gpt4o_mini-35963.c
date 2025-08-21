//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_EVIDENCES 100
#define MAX_DESC_LENGTH 256

// Struct to represent an evidence piece
typedef struct {
    int id;
    char description[MAX_DESC_LENGTH];
    int isSolved;
} Evidence;

// Mutex to control access to evidence
pthread_mutex_t mutex;

// Function to examine evidence
void *examine_evidence(void *arg) {
    Evidence *evidence = (Evidence *)arg;

    // Simulating a pause to examine the evidence
    sleep(1);
    
    pthread_mutex_lock(&mutex); // Lock the mutex
    printf("Examining Evidence ID: %d\n", evidence->id);
    // A simple logic to mark evidence as solved for demonstration purposes
    if (!evidence->isSolved) {
        printf("Solving Evidence: %s\n", evidence->description);
        evidence->isSolved = 1; // Mark as solved
    } else {
        printf("Evidence ID: %d is already solved.\n", evidence->id);
    }
    pthread_mutex_unlock(&mutex); // Unlock the mutex
    return NULL;
}

// Function to present the case
void present_case(Evidence evidences[], int count) {
    printf("Presenting the case...\n");
    
    // Create threads to examine each piece of evidence
    pthread_t threads[MAX_EVIDENCES];
    
    for (int i = 0; i < count; i++) {
        if (evidences[i].id != -1) { // Skip unsolved evidence
            pthread_create(&threads[i], NULL, examine_evidence, (void *)&evidences[i]);
        }
    }
    
    // Join all threads
    for (int i = 0; i < count; i++) {
        if (evidences[i].id != -1) {
            pthread_join(threads[i], NULL);
        }
    }
    
    printf("All evidence examined.\n");
}

// Function to initialize evidence
void initialize_evidence(Evidence evidences[], int *count) {
    *count = 0;
    for (int i = 0; i < MAX_EVIDENCES; i++) {
        evidences[i].id = i + 1;
        snprintf(evidences[i].description, sizeof(evidences[i].description), "Evidence Description %d", i + 1);
        evidences[i].isSolved = 0; // Marking as unsolved initially
        (*count)++;
    }
    printf("Initialized %d pieces of evidence.\n", *count);
}

int main() {
    // Initializing the mutex
    pthread_mutex_init(&mutex, NULL);
    
    // Array of evidence
    Evidence evidences[MAX_EVIDENCES];
    int count = 0;

    // Initialize the evidence pieces
    initialize_evidence(evidences, &count);

    // Present the case for investigation
    present_case(evidences, count);
    
    // Clean up
    pthread_mutex_destroy(&mutex);

    return 0;
}