//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[50];
    int age;
    float height;
    float weight;
    int steps;
} user_data;

void create_user(user_data *user) {
    printf("Enter your name: ");
    scanf("%s", user->name);
    printf("Enter your age: ");
    scanf("%d", &user->age);
    printf("Enter your height (in cm): ");
    scanf("%f", &user->height);
    printf("Enter your weight (in kg): ");
    scanf("%f", &user->weight);
    printf("Enter the number of steps you take in a day: ");
    scanf("%d", &user->steps);
}

void display_user(user_data user) {
    printf("\nName: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Height: %0.2f cm\n", user.height);
    printf("Weight: %0.2f kg\n", user.weight);
    printf("Steps: %d\n", user.steps);
}

void update_user(user_data *user) {
    printf("Enter 1 to update name, 2 to update age, 3 to update height, 4 to update weight, 5 to update steps: ");
    int choice;
    scanf("%d", &choice);
    switch(choice) {
        case 1:
            printf("Enter new name: ");
            scanf("%s", user->name);
            break;
        case 2:
            printf("Enter new age: ");
            scanf("%d", &user->age);
            break;
        case 3:
            printf("Enter new height (in cm): ");
            scanf("%f", &user->height);
            break;
        case 4:
            printf("Enter new weight (in kg): ");
            scanf("%f", &user->weight);
            break;
        case 5:
            printf("Enter new number of steps: ");
            scanf("%d", &user->steps);
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }
}

void delete_user(user_data *user) {
    printf("Are you sure you want to delete this user? (y/n): ");
    char choice;
    scanf("%c", &choice);
    if(choice == 'y' || choice == 'Y') {
        printf("User deleted.\n");
        free(user);
    } else {
        printf("User not deleted.\n");
    }
}

void main() {
    user_data user;
    create_user(&user);
    display_user(user);
    update_user(&user);
    display_user(user);
    delete_user(&user);
    return 0;
}