//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_EXERCISES 50
#define MAX_WORKOUTS 100

typedef struct {
  char name[30];
  char description[100];
  int calories;
  int duration;
} Exercise;

typedef struct {
  int day;
  int month;
  int year;
  int exercises[MAX_EXERCISES];
  int duration;
  int calories;
} Workout;

typedef struct {
  char name[30];
  char email[50];
  int age;
  int gender;
  int weight;
  int height;
  int bmi;
  int workouts[MAX_WORKOUTS];
} User;

void init_user(User* user) {
  strcpy(user->name, "John Doe");
  strcpy(user->email, "johndoe@example.com");
  user->age = 25;
  user->gender = 1;
  user->weight = 70;
  user->height = 170;
  user->bmi = 25;
  for (int i = 0; i < MAX_WORKOUTS; i++) {
    user->workouts[i] = 0;
  }
}

void init_exercise(Exercise* exercise) {
  strcpy(exercise->name, "Bench Press");
  strcpy(exercise->description, "Pulls down a weighted barbell");
  exercise->calories = 250;
  exercise->duration = 30;
}

void init_workout(Workout* workout) {
  workout->day = 1;
  workout->month = 1;
  workout->year = 2023;
  workout->exercises[0] = 1;
  workout->exercises[1] = 2;
  workout->exercises[2] = 3;
  workout->duration = 90;
  workout->calories = 750;
}

int main() {
  User user;
  Exercise exercises[MAX_EXERCISES];
  Workout workouts[MAX_WORKOUTS];

  init_user(&user);

  for (int i = 0; i < MAX_EXERCISES; i++) {
    init_exercise(&exercises[i]);
  }

  for (int i = 0; i < MAX_WORKOUTS; i++) {
    init_workout(&workouts[i]);
  }

  printf("User: %s\n", user.name);
  printf("Email: %s\n", user.email);
  printf("Age: %d\n", user.age);
  printf("Gender: %d\n", user.gender);
  printf("Weight: %d\n", user.weight);
  printf("Height: %d\n", user.height);
  printf("BMI: %d\n", user.bmi);

  printf("Exercises:");
  for (int i = 0; i < MAX_EXERCISES; i++) {
    printf(" %s", exercises[i].name);
  }
  printf("\n");

  printf("Workouts:");
  for (int i = 0; i < MAX_WORKOUTS; i++) {
    printf(" %d/%d/%d", workouts[i].day, workouts[i].month, workouts[i].year);
  }
  printf("\n");

  return 0;
}