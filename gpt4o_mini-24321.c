//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 100
#define MAX_ENTRIES 100

typedef struct {
    char date[11];
    char exercise[30];
    int duration; // in minutes
    int caloriesBurned;
} Workout;

typedef struct {
    char date[11];
    char food[50];
    int caloriesConsumed;
} NutritionEntry;

typedef struct {
    Workout workouts[MAX_WORKOUTS];
    NutritionEntry nutrition[MAX_ENTRIES];
    int numWorkouts;
    int numNutrition;
} FitnessTracker;

void addWorkout(FitnessTracker *tracker);
void addNutrition(FitnessTracker *tracker);
void viewSummary(FitnessTracker *tracker);
void saveData(FitnessTracker *tracker);
void loadData(FitnessTracker *tracker);

int main() {
    FitnessTracker tracker;
    tracker.numWorkouts = 0;
    tracker.numNutrition = 0;

    loadData(&tracker);

    int choice;
    do {
        printf("\n--- Fitness Tracker ---\n");
        printf("1. Add Workout\n");
        printf("2. Add Nutrition\n");
        printf("3. View Summary\n");
        printf("4. Save Data\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch(choice) {
            case 1:
                addWorkout(&tracker);
                break;
            case 2:
                addNutrition(&tracker);
                break;
            case 3:
                viewSummary(&tracker);
                break;
            case 4:
                saveData(&tracker);
                break;
            case 5:
                saveData(&tracker);
                printf("Exiting program. Data saved!\n");
                break;
            default:
                printf("Invalid option! Please choose again.\n");
        }
    } while (choice != 5);

    return 0;
}

void addWorkout(FitnessTracker *tracker) {
    if (tracker->numWorkouts >= MAX_WORKOUTS) {
        printf("Workout limit reached!\n");
        return;
    }
    
    Workout *w = &tracker->workouts[tracker->numWorkouts];
    printf("Enter date (YYYY-MM-DD): ");
    fgets(w->date, sizeof(w->date), stdin);
    w->date[strcspn(w->date, "\n")] = 0; // remove newline
    
    printf("Enter exercise: ");
    fgets(w->exercise, sizeof(w->exercise), stdin);
    w->exercise[strcspn(w->exercise, "\n")] = 0; // remove newline
    
    printf("Enter duration (in minutes): ");
    scanf("%d", &w->duration);
    
    printf("Enter calories burned: ");
    scanf("%d", &w->caloriesBurned);
    getchar(); // consume newline

    tracker->numWorkouts++;
}

void addNutrition(FitnessTracker *tracker) {
    if (tracker->numNutrition >= MAX_ENTRIES) {
        printf("Nutrition limit reached!\n");
        return;
    }

    NutritionEntry *n = &tracker->nutrition[tracker->numNutrition];
    printf("Enter date (YYYY-MM-DD): ");
    fgets(n->date, sizeof(n->date), stdin);
    n->date[strcspn(n->date, "\n")] = 0; // remove newline
    
    printf("Enter food item: ");
    fgets(n->food, sizeof(n->food), stdin);
    n->food[strcspn(n->food, "\n")] = 0; // remove newline
    
    printf("Enter calories consumed: ");
    scanf("%d", &n->caloriesConsumed);
    getchar(); // consume newline

    tracker->numNutrition++;
}

void viewSummary(FitnessTracker *tracker) {
    printf("\n--- Summary ---\n");
    printf("Workouts:\n");
    for (int i = 0; i < tracker->numWorkouts; i++) {
        printf("Date: %s, Exercise: %s, Duration: %d min, Calories Burned: %d\n",
                tracker->workouts[i].date,
                tracker->workouts[i].exercise,
                tracker->workouts[i].duration,
                tracker->workouts[i].caloriesBurned);
    }

    printf("\nNutrition:\n");
    for (int i = 0; i < tracker->numNutrition; i++) {
        printf("Date: %s, Food: %s, Calories: %d\n",
                tracker->nutrition[i].date,
                tracker->nutrition[i].food,
                tracker->nutrition[i].caloriesConsumed);
    }
}

void saveData(FitnessTracker *tracker) {
    FILE *file = fopen("fitness_data.txt", "w");
    if (!file) {
        printf("Error saving data!\n");
        return;
    }
    
    // Save workouts
    for (int i = 0; i < tracker->numWorkouts; i++) {
        fprintf(file, "Workout|%s|%s|%d|%d\n",
                tracker->workouts[i].date,
                tracker->workouts[i].exercise,
                tracker->workouts[i].duration,
                tracker->workouts[i].caloriesBurned);
    }
    
    // Save nutrition
    for (int i = 0; i < tracker->numNutrition; i++) {
        fprintf(file, "Nutrition|%s|%s|%d\n",
                tracker->nutrition[i].date,
                tracker->nutrition[i].food,
                tracker->nutrition[i].caloriesConsumed);
    }

    fclose(file);
    printf("Data saved successfully!\n");
}

void loadData(FitnessTracker *tracker) {
    FILE *file = fopen("fitness_data.txt", "r");
    if (!file) {
        return; // No previous data, so we can start fresh
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char type[15];
        sscanf(line, "%[^|]|", type);
        if (strcmp(type, "Workout") == 0) {
            Workout *w = &tracker->workouts[tracker->numWorkouts];
            sscanf(line, "%[^|]|%[^|]|%d|%d", 
                   w->date, w->exercise, &w->duration, &w->caloriesBurned);
            tracker->numWorkouts++;
        } else if (strcmp(type, "Nutrition") == 0) {
            NutritionEntry *n = &tracker->nutrition[tracker->numNutrition];
            sscanf(line, "%[^|]|%[^|]|%d", 
                   n->date, n->food, &n->caloriesConsumed);
            tracker->numNutrition++;
        }
    }

    fclose(file);
    printf("Data loaded successfully!\n");
}