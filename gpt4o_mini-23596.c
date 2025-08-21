//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SERVICES 20
#define NAME_SIZE 50

typedef struct {
    char name[NAME_SIZE];
    int priority; // Lower number = Higher priority
    int bootTime; // Time taken to boot this service
} Service;

void swap(Service *xp, Service *yp) {
    Service temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bubbleSort(Service arr[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].priority > arr[j + 1].priority) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void simulateBoot(Service services[], int count) {
    printf("Beginning Optimized Boot Sequence...\n");
    for (int i = 0; i < count; i++) {
        printf("Booting service: %s (Time: %d seconds)\n", services[i].name, services[i].bootTime);
        sleep(services[i].bootTime);
    }
    printf("All services booted successfully!\n");
}

int main() {
    Service services[MAX_SERVICES] = {
        {"Network Service", 2, 3},
        {"Database Service", 1, 5},
        {"Web Server", 3, 2},
        {"Logging Service", 5, 1},
        {"Security Service", 4, 4}
    };
    
    int numberOfServices = 5;

    printf("Original Boot Sequence:\n");
    for (int i = 0; i < numberOfServices; i++) {
        printf("Service: %s, Priority: %d, BootTime: %d\n", services[i].name, services[i].priority, services[i].bootTime);
    }

    bubbleSort(services, numberOfServices);
    
    printf("\nOptimized Boot Sequence:\n");
    for (int i = 0; i < numberOfServices; i++) {
        printf("Service: %s, Priority: %d, BootTime: %d\n", services[i].name, services[i].priority, services[i].bootTime);
    }

    simulateBoot(services, numberOfServices);

    printf("\nBoot Optimization Complete!\n");
    return 0;
}