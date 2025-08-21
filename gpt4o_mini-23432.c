//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_RECORDS 1000
#define MAX_LENGTH 100
#define NUM_THREADS 4

typedef struct {
    char data[MAX_RECORDS][MAX_LENGTH];
    int recordCount;
} Dataset;

typedef struct {
    Dataset *dataset;
    int thread_id;
} ThreadData;

void *analyze_data(void *arg) {
    ThreadData *td = (ThreadData *)arg;
    Dataset *dataset = td->dataset;
    char searchTerm[MAX_LENGTH];
    int count = 0;

    snprintf(searchTerm, MAX_LENGTH, "Term%d", td->thread_id);
    for (int i = 0; i < dataset->recordCount; i++) {
        if (strstr(dataset->data[i], searchTerm) != NULL) {
            count++;
        }
    }

    printf("Thread %d found %d occurrences of '%s'\n", td->thread_id, count, searchTerm);
    return NULL;
}

void generate_data(Dataset *dataset, int numRecords) {
    srand(time(0));
    for (int i = 0; i < numRecords; i++) {
        int term = rand() % 5; // Get a random term from 0 to 4
        snprintf(dataset->data[i], MAX_LENGTH, "This is a sample text with Term%d.", term);
    }
    dataset->recordCount = numRecords;
}

int main() {
    Dataset dataset;
    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];

    // Generate dataset
    generate_data(&dataset, MAX_RECORDS);

    // Create threads to analyze data
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].dataset = &dataset;
        threadData[i].thread_id = i;
        pthread_create(&threads[i], NULL, analyze_data, (void *)&threadData[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Data analysis complete.\n");
    return 0;
}