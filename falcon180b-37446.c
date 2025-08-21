//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct workout {
    char name[50];
    int duration;
    int calories;
};

struct user {
    char name[50];
    int age;
    int weight;
    int height;
    int steps;
    int heart_rate;
    struct workout workout[10];
};

void add_workout(struct user *user, char *name, int duration, int calories) {
    int i = 0;
    while (i < 10 && user->workout[i].name[0]!= '\0') {
        i++;
    }
    strcpy(user->workout[i].name, name);
    user->workout[i].duration = duration;
    user->workout[i].calories = calories;
}

void display_workout(struct user *user) {
    int i = 0;
    while (i < 10 && user->workout[i].name[0]!= '\0') {
        printf("Workout %d:\n", i+1);
        printf("Name: %s\n", user->workout[i].name);
        printf("Duration: %d minutes\n", user->workout[i].duration);
        printf("Calories burned: %d\n\n", user->workout[i].calories);
        i++;
    }
}

void update_user_info(struct user *user) {
    printf("Enter your name: ");
    scanf("%s", user->name);
    printf("Enter your age: ");
    scanf("%d", &user->age);
    printf("Enter your weight in pounds: ");
    scanf("%d", &user->weight);
    printf("Enter your height in inches: ");
    scanf("%d", &user->height);
    printf("Enter your steps taken today: ");
    scanf("%d", &user->steps);
    printf("Enter your heart rate in beats per minute: ");
    scanf("%d", &user->heart_rate);
}

int main() {
    struct user user;
    strcpy(user.name, "John Doe");
    user.age = 30;
    user.weight = 180;
    user.height = 72;
    user.steps = 10000;
    user.heart_rate = 70;

    add_workout(&user, "Running", 30, 300);
    add_workout(&user, "Cycling", 45, 400);
    add_workout(&user, "Swimming", 60, 500);

    display_workout(&user);

    update_user_info(&user);

    return 0;
}