//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom data type for Performance-Critical Component
struct PerformanceCriticalComponent {
    char name[20];
    int priority;
    int status;
    int criticality;
};

// Function to initialize Performance-Critical Component
void initializePerformanceCriticalComponent(struct PerformanceCriticalComponent *component, char *name, int priority, int status, int criticality) {
    strcpy(component->name, name);
    component->priority = priority;
    component->status = status;
    component->criticality = criticality;
}

// Function to print Performance-Critical Component details
void printPerformanceCriticalComponent(struct PerformanceCriticalComponent *component) {
    printf("Name: %s\n", component->name);
    printf("Priority: %d\n", component->priority);
    printf("Status: %d\n", component->status);
    printf("Criticality: %d\n", component->criticality);
}

// Function to perform some critical action using Performance-Critical Component
void performCriticalAction(struct PerformanceCriticalComponent *component) {
    // Perform critical action based on the status of the component
    if (component->status == 0) {
        printf("Critical action cannot be performed. Component is inactive.\n");
        return;
    }

    // Simulate some critical action
    printf("Performing critical action using %s component\n", component->name);
}

// Main function
int main() {
    // Create Performance-Critical Component
    struct PerformanceCriticalComponent component;

    // Initialize Performance-Critical Component
    initializePerformanceCriticalComponent(&component, "Engine Control Unit", 10, 1, 5);

    // Print Performance-Critical Component details
    printPerformanceCriticalComponent(&component);

    // Perform critical action using Performance-Critical Component
    performCriticalAction(&component);

    return 0;
}