//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1000
#define NUM_THREADS 4

// Struct to hold a single resume
typedef struct {
    char name[50];
    char education[100];
    char work_experience[200];
} Resume;

// Function to be executed by each thread
void *parse_resume(void *arg) {
    Resume *resume = (Resume *) arg;
    printf("Parsing resume for %s...\n", resume->name);
    // Perform parsing operations here
    pthread_exit(0);
}

// Main function
int main() {
    char resumes[NUM_THREADS][MAX_RESUME_LENGTH];
    int resume_lengths[NUM_THREADS];
    pthread_t threads[NUM_THREADS];

    // Populate resumes array with sample data
    strcpy(resumes[0], "John Doe\nBachelor's degree in Computer Science\nWorked at Google for 5 years");
    resume_lengths[0] = strlen(resumes[0]);

    strcpy(resumes[1], "Jane Smith\nMaster's degree in Electrical Engineering\nWorked at Microsoft for 3 years");
    resume_lengths[1] = strlen(resumes[1]);

    strcpy(resumes[2], "Bob Johnson\nPhD in Mathematics\nWorked at Apple for 7 years");
    resume_lengths[2] = strlen(resumes[2]);

    strcpy(resumes[3], "Alice Williams\nBachelor's degree in Mechanical Engineering\nWorked at Amazon for 2 years");
    resume_lengths[3] = strlen(resumes[3]);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, parse_resume, (void *) &resumes[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}