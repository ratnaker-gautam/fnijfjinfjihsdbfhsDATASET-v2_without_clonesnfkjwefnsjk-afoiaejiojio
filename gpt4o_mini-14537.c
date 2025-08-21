//GPT-4o-mini DATASET v1.0 Category: Unit converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 5

typedef struct {
    int thread_id;
    double value;
    char unit_from[10];
    char unit_to[10];
} ConversionRequest;

void* convert_units(void* arg) {
    ConversionRequest* req = (ConversionRequest*) arg;
    double result = 0.0;

    if (strcmp(req->unit_from, "meters") == 0) {
        if (strcmp(req->unit_to, "kilometers") == 0) {
            result = req->value / 1000;
        } else if (strcmp(req->unit_to, "feet") == 0) {
            result = req->value * 3.28084;
        } else if (strcmp(req->unit_to, "miles") == 0) {
            result = req->value / 1609.34;
        }
    } else if (strcmp(req->unit_from, "kilometers") == 0) {
        if (strcmp(req->unit_to, "meters") == 0) {
            result = req->value * 1000;
        } else if (strcmp(req->unit_to, "feet") == 0) {
            result = req->value * 3280.84;
        } else if (strcmp(req->unit_to, "miles") == 0) {
            result = req->value / 1.60934;
        }
    } else if (strcmp(req->unit_from, "feet") == 0) {
        if (strcmp(req->unit_to, "meters") == 0) {
            result = req->value / 3.28084;
        } else if (strcmp(req->unit_to, "kilometers") == 0) {
            result = req->value / 3280.84;
        } else if (strcmp(req->unit_to, "miles") == 0) {
            result = req->value / 5280;
        }
    } else if (strcmp(req->unit_from, "miles") == 0) {
        if (strcmp(req->unit_to, "meters") == 0) {
            result = req->value * 1609.34;
        } else if (strcmp(req->unit_to, "kilometers") == 0) {
            result = req->value * 1.60934;
        } else if (strcmp(req->unit_to, "feet") == 0) {
            result = req->value * 5280;
        }
    } else {
        fprintf(stderr, "Unknown unit conversion request from '%s' to '%s'.\n", req->unit_from, req->unit_to);
        return NULL;
    }

    printf("Thread %d: %.2f %s = %.2f %s\n", req->thread_id, req->value, req->unit_from, result, req->unit_to);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    ConversionRequest requests[MAX_THREADS];
    int i;

    char* units[4] = {"meters", "kilometers", "feet", "miles"};
    double values[5] = {1000.0, 1.0, 5280.0, 2.0, 5000.0};

    for (i = 0; i < MAX_THREADS; i++) {
        requests[i].thread_id = i + 1;
        requests[i].value = values[i % 5]; // Cycle through values
        strcpy(requests[i].unit_from, units[i % 4]); // Cycle through units
        strcpy(requests[i].unit_to, units[(i + 1) % 4]); // Convert to next unit

        // Create a thread for conversion
        if (pthread_create(&threads[i], NULL, convert_units, (void*) &requests[i])) {
            fprintf(stderr, "Error creating thread %d\n", i + 1);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All conversions completed successfully.\n");
    return 0;
}