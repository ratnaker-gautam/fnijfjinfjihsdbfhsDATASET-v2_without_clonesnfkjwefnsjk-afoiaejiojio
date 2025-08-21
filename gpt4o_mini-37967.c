//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 100
#define SERVICE_NAME_LENGTH 50

typedef struct {
    char name[SERVICE_NAME_LENGTH];
    int priority;
} Service;

void initialize_services(Service *services, int *count) {
    strcpy(services[(*count)++].name, "Network Manager");
    services[(*count) - 1].priority = 1;
    
    strcpy(services[(*count)++].name, "Database Service");
    services[(*count) - 1].priority = 3;

    strcpy(services[(*count)++].name, "Display Manager");
    services[(*count) - 1].priority = 2;

    strcpy(services[(*count)++].name, "Logging Service");
    services[(*count) - 1].priority = 4;

    strcpy(services[(*count)++].name, "Firewall");
    services[(*count) - 1].priority = 5;
}

int compare_priority(const void *a, const void *b) {
    Service *serviceA = (Service *) a;
    Service *serviceB = (Service *) b;
    return serviceA->priority - serviceB->priority;
}

void optimize_boot_order(Service *services, int count) {
    qsort(services, count, sizeof(Service), compare_priority);
}

void display_services(Service *services, int count) {
    printf("Optimized Boot Service Order:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Priority: %d)\n", i + 1, services[i].name, services[i].priority);
    }
}

int main() {
    Service services[MAX_SERVICES];
    int count = 0;

    // Initialize services
    initialize_services(services, &count);

    // Optimize boot order based on priority
    optimize_boot_order(services, count);

    // Display the optimized order
    display_services(services, count);

    return 0;
}