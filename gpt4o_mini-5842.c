//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int loadTime; // in milliseconds
} Service;

void printLoadingOrder(Service* services, int count) {
    printf("Loading Services in the Order of Optimization:\n");
    for (int i = 0; i < count; i++) {
        printf("%s (Load Time: %d ms)\n", services[i].name, services[i].loadTime);
    }
}

int compareServices(const void* a, const void* b) {
    return ((Service*)a)->loadTime - ((Service*)b)->loadTime;
}

void optimizeBootOrder(Service* services, int count) {
    qsort(services, count, sizeof(Service), compareServices);
    printLoadingOrder(services, count);
}

void loadServices(Service* services, int count) {
    printf("Loading Services...\n");
    for (int i = 0; i < count; i++) {
        printf("Loading %s...\n", services[i].name);
        usleep(services[i].loadTime * 1000); // Simulate load time with sleep
        printf("%s loaded successfully!\n", services[i].name);
    }
}

void addService(Service* services, int* count, const char* name, int loadTime) {
    if (*count < MAX_SERVICES) {
        strncpy(services[*count].name, name, NAME_LENGTH);
        services[*count].loadTime = loadTime;
        (*count)++;
    } else {
        printf("Max services reached. Cannot add more.\n");
    }
}

int main() {
    Service services[MAX_SERVICES];
    int serviceCount = 0;

    // Adding services with random load times
    addService(services, &serviceCount, "Service A", 500);
    addService(services, &serviceCount, "Service B", 200);
    addService(services, &serviceCount, "Service C", 300);
    addService(services, &serviceCount, "Service D", 100);
    addService(services, &serviceCount, "Service E", 700);
    addService(services, &serviceCount, "Service F", 400);
    addService(services, &serviceCount, "Service G", 600);
    
    printf("Initial Load Order:\n");
    printLoadingOrder(services, serviceCount);

    optimizeBootOrder(services, serviceCount);
    loadServices(services, serviceCount);

    printf("Boot process completed successfully!\n");
    return 0;
}