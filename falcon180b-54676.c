//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Struct to hold user information
typedef struct {
    char name[50];
    int age;
    int weight;
    int height;
    int steps;
    int calories;
} User;

// Function to create a new user
User* createUser(char* name, int age, int weight, int height) {
    User* user = (User*) malloc(sizeof(User));
    strcpy(user->name, name);
    user->age = age;
    user->weight = weight;
    user->height = height;
    user->steps = 0;
    user->calories = 0;
    return user;
}

// Function to update user steps and calories
void updateUser(User* user, int steps, int calories) {
    user->steps += steps;
    user->calories += calories;
}

// Function to display user information
void displayUser(User* user) {
    printf("Name: %s\n", user->name);
    printf("Age: %d\n", user->age);
    printf("Weight: %d lbs\n", user->weight);
    printf("Height: %d in\n", user->height);
    printf("Steps: %d\n", user->steps);
    printf("Calories burned: %d\n", user->calories);
}

// Function to get current time as string
char* getCurrentTime() {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    char timeStr[80];
    strftime(timeStr, 80, "%Y-%m-%d %H:%M:%S", t);
    return strdup(timeStr);
}

int main() {
    char name[50];
    int age, weight, height;
    printf("Enter your name: ");
    scanf("%s", name);
    printf("Enter your age: ");
    scanf("%d", &age);
    printf("Enter your weight in lbs: ");
    scanf("%d", &weight);
    printf("Enter your height in in: ");
    scanf("%d", &height);

    User* user = createUser(name, age, weight, height);

    int choice;
    do {
        printf("\nFitness Tracker Menu:\n");
        printf("1. Update steps and calories\n");
        printf("2. Display user information\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                int steps, calories;
                printf("Enter number of steps: ");
                scanf("%d", &steps);
                printf("Enter number of calories burned: ");
                scanf("%d", &calories);
                updateUser(user, steps, calories);
                break;
            case 2:
                displayUser(user);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice!= 3);

    free(user);
    return 0;
}