//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of exercises that can be tracked
#define MAX_EXERCISES 100

// Define the structure for an exercise
typedef struct {
    char name[50];
    int sets;
    int reps;
    int weight;
    double caloriesBurned;
} Exercise;

// Declare the global array of exercises
Exercise exercises[MAX_EXERCISES];

int main(int argc, char *argv[]) {

    // Initialize the number of exercises to 0
    int numExercises = 0;

    // Loop until the user is done adding exercises
    while (1) {

        // Print the menu
        printf("Fitness Tracker Menu:\n");
        printf("1. Add exercise\n");
        printf("2. View exercises\n");
        printf("3. Calculate total calories burned\n");
        printf("4. Exit\n");

        // Get the user's choice
        int choice;
        scanf("%d", &choice);

        // Handle the user's choice
        switch (choice) {

        case 1:
            // Add an exercise
            printf("Enter the name of the exercise: ");
            scanf("%s", exercises[numExercises].name);
            printf("Enter the number of sets: ");
            scanf("%d", &exercises[numExercises].sets);
            printf("Enter the number of reps: ");
            scanf("%d", &exercises[numExercises].reps);
            printf("Enter the weight in pounds: ");
            scanf("%d", &exercises[numExercises].weight);
            exercises[numExercises].caloriesBurned = (double)exercises[numExercises].weight * exercises[numExercises].reps * exercises[numExercises].sets / 500;
            numExercises++;
            break;

        case 2:
            // View the exercises
            printf("Exercise Name | Sets | Reps | Weight (lbs) | Calories Burned\n");
            for (int i = 0; i < numExercises; i++) {
                printf("%s | %d | %d | %d | %.2f\n", exercises[i].name, exercises[i].sets, exercises[i].reps, exercises[i].weight, exercises[i].caloriesBurned);
            }
            break;

        case 3:
            // Calculate the total calories burned
            double totalCaloriesBurned = 0;
            for (int i = 0; i < numExercises; i++) {
                totalCaloriesBurned += exercises[i].caloriesBurned;
            }
            printf("Total calories burned: %.2f\n", totalCaloriesBurned);
            break;

        case 4:
            // Exit the program
            return 0;

        default:
            // Invalid choice
            printf("Invalid choice.\n");
        }
    }

    return 0;
}