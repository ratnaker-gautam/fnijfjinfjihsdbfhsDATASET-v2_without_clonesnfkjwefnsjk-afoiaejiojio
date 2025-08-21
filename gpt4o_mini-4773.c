//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_NAME_LENGTH 50
#define MAX_EXERCISES 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float height; // in meters
    float weight; // in kilograms
    int exercise_count;
    char exercises[MAX_EXERCISES][MAX_NAME_LENGTH];
} User;

void add_user(User users[], int *user_count) {
    if (*user_count >= MAX_USERS) {
        printf("Cannot add more users. User limit reached.\n");
        return;
    }
    
    User new_user;

    printf("Enter name: ");
    scanf("%s", new_user.name);
    printf("Enter age: ");
    scanf("%d", &new_user.age);
    printf("Enter height (in meters): ");
    scanf("%f", &new_user.height);
    printf("Enter weight (in kilograms): ");
    scanf("%f", &new_user.weight);
    new_user.exercise_count = 0; // initialize exercise count

    users[*user_count] = new_user;
    (*user_count)++;
    printf("User added successfully!\n");
}

void record_exercise(User *user) {
    if (user->exercise_count >= MAX_EXERCISES) {
        printf("Cannot record more exercises. Exercise limit reached.\n");
        return;
    }

    printf("Enter exercise name: ");
    scanf("%s", user->exercises[user->exercise_count]);
    user->exercise_count++;
    printf("Exercise recorded successfully!\n");
}

void view_user_data(User user) {
    printf("\nUser Information:\n");
    printf("Name: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Height: %.2f m\n", user.height);
    printf("Weight: %.2f kg\n", user.weight);
    printf("Exercises recorded (%d):\n", user.exercise_count);
    for (int i = 0; i < user.exercise_count; i++) {
        printf("%d. %s\n", i + 1, user.exercises[i]);
    }
}

void display_all_users(User users[], int user_count) {
    if (user_count == 0) {
        printf("No users found.\n");
        return;
    }
    for (int i = 0; i < user_count; i++) {
        printf("\nUser %d:\n", i + 1);
        view_user_data(users[i]);
    }
}

int main() {
    User users[MAX_USERS];
    int user_count = 0;
    int choice;

    while (1) {
        printf("\nFitness Tracker Menu:\n");
        printf("1. Add User\n");
        printf("2. Record Exercise\n");
        printf("3. View User Data\n");
        printf("4. Display All Users\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_user(users, &user_count);
                break;
            case 2: {
                int user_index;
                printf("Enter user index (1 to %d): ", user_count);
                scanf("%d", &user_index);
                if (user_index < 1 || user_index > user_count) {
                    printf("Invalid user index.\n");
                } else {
                    record_exercise(&users[user_index - 1]);
                }
                break;
            }
            case 3: {
                int user_index;
                printf("Enter user index (1 to %d): ", user_count);
                scanf("%d", &user_index);
                if (user_index < 1 || user_index > user_count) {
                    printf("Invalid user index.\n");
                } else {
                    view_user_data(users[user_index - 1]);
                }
                break;
            }
            case 4:
                display_all_users(users, user_count);
                break;
            case 5:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}