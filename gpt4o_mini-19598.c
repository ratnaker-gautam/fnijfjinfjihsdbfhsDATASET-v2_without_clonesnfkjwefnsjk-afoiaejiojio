//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 5

typedef struct {
    char name[20];
    int performance;
    int optimizationLevel;
} SystemComponent;

void optimizeComponent(SystemComponent *component) {
    // Base case: if optimization level reaches 5, stop
    if (component->optimizationLevel >= 5) {
        printf("Component \"%s\" is already fully optimized.\n", component->name);
        return;
    }

    // Recursive case: optimize the component
    printf("Optimizing component \"%s\" (Level %d)...\n", component->name, component->optimizationLevel);
    component->performance += 10; // Simulate performance boost
    component->optimizationLevel++;
    
    // Call the function recursively to further optimize
    optimizeComponent(component);
}

void optimizeSystem(SystemComponent components[], int size) {
    for (int i = 0; i < size; i++) {
        optimizeComponent(&components[i]);
    }
}

void printSystemStatus(SystemComponent components[], int size) {
    printf("\nSystem Status:\n");
    for (int i = 0; i < size; i++) {
        printf("Component \"%s\": Performance = %d, Optimization Level = %d\n", 
               components[i].name, components[i].performance, components[i].optimizationLevel);
    }
}

void initializeComponents(SystemComponent components[], int size) {
    for (int i = 0; i < size; i++) {
        snprintf(components[i].name, sizeof(components[i].name), "Component_%d", i + 1);
        components[i].performance = 50; // Starting performance
        components[i].optimizationLevel = 0; // Starting optimization level
    }
}

int main() {
    SystemComponent components[MAX_COMPONENTS];
    initializeComponents(components, MAX_COMPONENTS);

    printf("Initial System Status:\n");
    printSystemStatus(components, MAX_COMPONENTS);
    
    optimizeSystem(components, MAX_COMPONENTS);
    
    printSystemStatus(components, MAX_COMPONENTS);
    
    return 0;
}