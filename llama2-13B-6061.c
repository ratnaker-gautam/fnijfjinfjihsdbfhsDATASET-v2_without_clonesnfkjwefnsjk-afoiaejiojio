//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EXERCISES 10
#define MAX_VARIABLES 5

// Define a struct to hold exercise data
typedef struct exercise {
    char name[50];
    int num_ops;
    int ops[5];
} exercise;

// Define an array to hold all exercises
exercise exercises[MAX_EXERCISES];

// Function to generate random exercises
void generate_exercises(void) {
    int i, j;

    // Initialize all exercises with a random name and random operations
    for (i = 0; i < MAX_EXERCISES; i++) {
        sprintf(exercises[i].name, "Exercise %d", i + 1);
        for (j = 0; j < MAX_VARIABLES; j++) {
            exercises[i].ops[j] = rand() % 10 + 1;
        }
    }
}

// Function to evaluate an exercise
int evaluate_exercise(exercise *exercise) {
    int i, sum = 0;

    // Evaluate each operation in the exercise
    for (i = 0; i < exercise->num_ops; i++) {
        sum += exercise->ops[i];
    }

    // Return the sum of all operations
    return sum;
}

int main() {
    // Generate random exercises
    generate_exercises();

    // Print the exercises
    for (int i = 0; i < MAX_EXERCISES; i++) {
        printf("%d. %s\n", i + 1, exercises[i].name);
    }

    // Ask the user to select an exercise
    int choice;
    printf("Select an exercise (1-%d): ", MAX_EXERCISES);
    scanf("%d", &choice);

    // Evaluate the selected exercise
    exercise *exercise = &exercises[choice - 1];
    int result = evaluate_exercise(exercise);

    // Print the result
    printf("Result: %d\n", result);

    return 0;
}