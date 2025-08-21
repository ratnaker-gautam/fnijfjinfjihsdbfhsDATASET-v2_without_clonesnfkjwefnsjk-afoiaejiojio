//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Struct to hold user information
typedef struct {
    char name[100];
    int age;
    double weight;
    double height;
    double bmi;
} User;

// Function to calculate BMI
double calculateBMI(double weight, double height) {
    return weight / (height * height);
}

// Function to print user information
void printUserInfo(User user) {
    printf("Name: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Weight: %lf\n", user.weight);
    printf("Height: %lf\n", user.height);
    printf("BMI: %lf\n", user.bmi);
}

// Function to get user input
void getUserInput(User* user) {
    printf("Enter your name: ");
    scanf("%s", user->name);

    printf("Enter your age: ");
    scanf("%d", &user->age);

    printf("Enter your weight: ");
    scanf("%lf", &user->weight);

    printf("Enter your height: ");
    scanf("%lf", &user->height);
}

int main() {
    srand(time(NULL));

    int numUsers;
    printf("Enter the number of users: ");
    scanf("%d", &numUsers);

    User users[numUsers];

    for (int i = 0; i < numUsers; i++) {
        getUserInput(&users[i]);
        users[i].bmi = calculateBMI(users[i].weight, users[i].height);
    }

    printf("User information:\n");
    for (int i = 0; i < numUsers; i++) {
        printUserInfo(users[i]);
    }

    return 0;
}