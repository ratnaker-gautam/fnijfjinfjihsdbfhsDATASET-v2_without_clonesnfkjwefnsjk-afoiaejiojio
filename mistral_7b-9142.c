//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NAME_LENGTH 50

struct user_data {
    char name[MAX_NAME_LENGTH];
    float height, weight;
};

void get_user_data(struct user_data *user) {
    printf("Enter your name: ");
    fgets(user->name, MAX_NAME_LENGTH, stdin);
    user->name[strcspn(user->name, "\n")] = '\0';

    printf("Enter your height in meters: ");
    scanf("%f", &user->height);

    printf("Enter your weight in kilograms: ");
    scanf("%f", &user->weight);
}

float calculate_bmi(struct user_data user) {
    return user.weight / (pow(user.height, 2));
}

void print_user_info(struct user_data user, float bmi) {
    printf("\nName: %s\n", user.name);
    printf("Height: %.2fm\n", user.height);
    printf("Weight: %.2fkg\n", user.weight);
    printf("BMI: %.2f\n", bmi);

    if (bmi < 18.5) {
        printf("You are underweight.\n");
    } else if (bmi < 25) {
        printf("You have a normal weight.\n");
    } else if (bmi < 30) {
        printf("You are overweight.\n");
    } else {
        printf("You are obese.\n");
    }
}

int main() {
    struct user_data user;
    float bmi;

    get_user_data(&user);
    bmi = calculate_bmi(user);
    print_user_info(user, bmi);

    return 0;
}