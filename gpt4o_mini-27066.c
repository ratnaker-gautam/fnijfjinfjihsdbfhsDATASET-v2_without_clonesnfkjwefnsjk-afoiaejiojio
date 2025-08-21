//GPT-4o-mini DATASET v1.0 Category: Personal Finance Planner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold financial goals
typedef struct {
    char goalName[50];
    float targetAmount;
    float currentAmount;
    char deadline[11]; // Format: YYYY-MM-DD
} FinancialGoal;

// Function prototypes
void addGoal(FinancialGoal *goals, int *goalCount);
void viewGoals(const FinancialGoal *goals, int goalCount);
void updateGoal(FinancialGoal *goals, int goalCount);
void saveGoals(const FinancialGoal *goals, int goalCount);
void loadGoals(FinancialGoal *goals, int *goalCount);
void clearInputBuffer();

// Main function
int main() {
    FinancialGoal goals[100];
    int goalCount = 0;
    int choice;

    loadGoals(goals, &goalCount);

    do {
        printf("\n--- Personal Finance Planner ---\n");
        printf("1. Add Financial Goal\n");
        printf("2. View Financial Goals\n");
        printf("3. Update Financial Goal\n");
        printf("4. Save Goals to File\n");
        printf("5. Load Goals from File\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                addGoal(goals, &goalCount);
                break;
            case 2:
                viewGoals(goals, goalCount);
                break;
            case 3:
                updateGoal(goals, goalCount);
                break;
            case 4:
                saveGoals(goals, goalCount);
                break;
            case 5:
                loadGoals(goals, &goalCount);
                break;
            case 0:
                printf("Exiting the planner. Stay financially wise!\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

void addGoal(FinancialGoal *goals, int *goalCount) {
    if (*goalCount >= 100) {
        printf("Goal list is full! Cannot add more goals.\n");
        return;
    }

    printf("Enter goal name: ");
    fgets(goals[*goalCount].goalName, sizeof(goals[*goalCount].goalName), stdin);
    goals[*goalCount].goalName[strcspn(goals[*goalCount].goalName, "\n")] = 0; // Remove newline

    printf("Enter target amount: ");
    scanf("%f", &goals[*goalCount].targetAmount);
    clearInputBuffer();

    printf("Enter current amount: ");
    scanf("%f", &goals[*goalCount].currentAmount);
    clearInputBuffer();

    printf("Enter deadline (YYYY-MM-DD): ");
    fgets(goals[*goalCount].deadline, sizeof(goals[*goalCount].deadline), stdin);
    goals[*goalCount].deadline[strcspn(goals[*goalCount].deadline, "\n")] = 0; // Remove newline

    (*goalCount)++;
    printf("Goal added successfully!\n");
}

void viewGoals(const FinancialGoal *goals, int goalCount) {
    if (goalCount == 0) {
        printf("No financial goals added yet.\n");
        return;
    }

    printf("\n--- Financial Goals ---\n");
    for (int i = 0; i < goalCount; i++) {
        printf("%d. %s - Target: %.2f, Current: %.2f, Deadline: %s\n",
               i + 1, goals[i].goalName, goals[i].targetAmount, goals[i].currentAmount, goals[i].deadline);
    }
}

void updateGoal(FinancialGoal *goals, int goalCount) {
    int index;

    printf("Enter the number of the goal to update (1 to %d): ", goalCount);
    scanf("%d", &index);
    clearInputBuffer();

    if (index < 1 || index > goalCount) {
        printf("Invalid goal number.\n");
        return;
    }

    index--; // Adjust for zero-based indexing

    printf("Current Goal: %s - Target: %.2f, Current: %.2f, Deadline: %s\n",
           goals[index].goalName, goals[index].targetAmount, goals[index].currentAmount, goals[index].deadline);

    printf("Enter new target amount: ");
    scanf("%f", &goals[index].targetAmount);
    clearInputBuffer();

    printf("Enter new current amount: ");
    scanf("%f", &goals[index].currentAmount);
    clearInputBuffer();

    printf("Enter new deadline (YYYY-MM-DD): ");
    fgets(goals[index].deadline, sizeof(goals[index].deadline), stdin);
    goals[index].deadline[strcspn(goals[index].deadline, "\n")] = 0; // Remove newline

    printf("Goal updated successfully!\n");
}

void saveGoals(const FinancialGoal *goals, int goalCount) {
    FILE *file = fopen("goals.txt", "w");
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }

    for (int i = 0; i < goalCount; i++) {
        fprintf(file, "%s,%f,%f,%s\n", goals[i].goalName, goals[i].targetAmount, goals[i].currentAmount, goals[i].deadline);
    }

    fclose(file);
    printf("Goals saved to file successfully!\n");
}

void loadGoals(FinancialGoal *goals, int *goalCount) {
    FILE *file = fopen("goals.txt", "r");
    if (file == NULL) {
        printf("No previous goals found. Starting fresh!\n");
        return;
    }

    while (fscanf(file, "%49[^,],%f,%f,%10s\n", 
                  goals[*goalCount].goalName,
                  &goals[*goalCount].targetAmount,
                  &goals[*goalCount].currentAmount,
                  goals[*goalCount].deadline) == 4) {
        (*goalCount)++;
    }

    fclose(file);
    printf("Goals loaded successfully!\n");
}

// Clear input buffer function to handle extra characters
void clearInputBuffer() {
    while (getchar() != '\n');
}