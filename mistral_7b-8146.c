//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_USERS 100

typedef struct {
    char name[50];
    int age;
    double height_cm;
    double weight_kg;
    double steps;
    double calories_burned;
} User;

void calculate_metrics(User* user) {
    user->calories_burned = user->steps * 0.2;
    user->weight_kg = user->weight_kg / (pow(user->height_cm / 100, 2));
}

int main() {
    User users[MAX_USERS];
    int num_users = 0;

    while (num_users < MAX_USERS) {
        printf("Enter user name (up to 50 characters): ");
        scanf("%s", users[num_users].name);
        getchar();

        printf("Enter user age: ");
        scanf("%d", &users[num_users].age);

        printf("Enter user height (in cm): ");
        scanf("%lf", &users[num_users].height_cm);

        printf("Enter user weight (in kg): ");
        scanf("%lf", &users[num_users].weight_kg);

        printf("Enter number of steps for the day: ");
        scanf("%lf", &users[num_users].steps);

        calculate_metrics(&users[num_users]);

        printf("\nUser information:\n");
        printf("Name: %s\n", users[num_users].name);
        printf("Age: %d\n", users[num_users].age);
        printf("Height (cm): %.2lf\n", users[num_users].height_cm);
        printf("Weight (kg): %.2lf\n", users[num_users].weight_kg);
        printf("Steps: %.0lf\n", users[num_users].steps);
        printf("Calories burned: %.2lf\n", users[num_users].calories_burned);
        printf("BMI: %.2f\n", users[num_users].weight_kg / (pow(users[num_users].height_cm / 100, 2)));

        num_users++;
    }

    printf("\nMaximum number of users reached.\n");

    return 0;
}