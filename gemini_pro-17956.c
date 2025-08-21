//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

// Define custom data structure for flexibility
typedef struct {
    int value;
    char* name;
} Entity;

// Utility function to swap two entities
void swap(Entity* a, Entity* b) {
    Entity temp = *a;
    *a = *b;
    *b = temp;
}

// Custom comparison function for sorting entities
int compare_entities(const void* a, const void* b) {
    Entity* ea = (Entity*)a;
    Entity* eb = (Entity*)b;
    return ea->value - eb->value;
}

// Custom sorting function using qsort()
void sort_entities(Entity* entities, int n) {
    // Allocate memory for temporary storage of sorted entities
    Entity* sorted = malloc(n * sizeof(Entity));
    if (!sorted) return;

    // Copy entities to temporary storage
    for (int i = 0; i < n; i++) sorted[i] = entities[i];

    // Sort the temporary storage
    qsort(sorted, n, sizeof(Entity), compare_entities);

    // Copy sorted entities back to original array
    for (int i = 0; i < n; i++) entities[i] = sorted[i];

    // Free temporary storage
    free(sorted);
}

int main() {
    // Initialize an array of entities
    Entity entities[] = {
        {10, "John Doe"},
        {5, "Jane Smith"},
        {15, "Peter Jones"},
        {20, "Mary Johnson"},
        {12, "Michael Williams"}
    };

    // Get the number of entities
    int n = sizeof(entities) / sizeof(entities[0]);

    // Print original entity order
    printf("Original order:\n");
    for (int i = 0; i < n; i++) {
        printf("%d: %s\n", entities[i].value, entities[i].name);
    }

    // Sort the entities using custom sorting function
    sort_entities(entities, n);

    // Print sorted entity order
    printf("\nSorted order:\n");
    for (int i = 0; i < n; i++) {
        printf("%d: %s\n", entities[i].value, entities[i].name);
    }

    return 0;
}