//Falcon-180B DATASET v1.0 Category: Memory management ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Define a struct to represent a knight in our kingdom
typedef struct {
    char *name;
    int age;
    int strength;
} Knight;

// Function to initialize a new knight with given attributes
Knight *create_knight(char *name, int age, int strength) {
    Knight *new_knight = (Knight *) malloc(sizeof(Knight));

    if (new_knight == NULL) {
        printf("Error: Failed to allocate memory for new knight.\n");
        return NULL;
    }

    new_knight->name = (char *) malloc((strlen(name) + 1) * sizeof(char));

    if (new_knight->name == NULL) {
        printf("Error: Failed to allocate memory for knight's name.\n");
        free(new_knight);
        return NULL;
    }

    strcpy(new_knight->name, name);
    new_knight->age = age;
    new_knight->strength = strength;

    return new_knight;
}

// Function to display information about a knight
void display_knight_info(Knight *knight) {
    if (knight == NULL) {
        printf("Error: Invalid knight pointer.\n");
        return;
    }

    printf("Name: %s\n", knight->name);
    printf("Age: %d\n", knight->age);
    printf("Strength: %d\n", knight->strength);
}

// Function to free memory allocated for a knight
void free_knight(Knight *knight) {
    if (knight == NULL) {
        printf("Error: Invalid knight pointer.\n");
        return;
    }

    free(knight->name);
    free(knight);
}

int main() {
    // Create a new knight
    Knight *sir_lancelot = create_knight("Sir Lancelot", 35, 95);

    // Display information about the knight
    display_knight_info(sir_lancelot);

    // Free memory allocated for the knight
    free_knight(sir_lancelot);

    return 0;
}