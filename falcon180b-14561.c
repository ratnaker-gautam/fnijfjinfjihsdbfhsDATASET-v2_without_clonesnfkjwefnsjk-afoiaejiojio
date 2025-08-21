//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EXERCISES 10
#define MAX_DAYS 30

struct Exercise {
    char name[50];
    int duration;
    int calories;
};

struct Day {
    int day;
    struct Exercise exercises[MAX_EXERCISES];
};

void initialize_day(struct Day* day) {
    for (int i = 0; i < MAX_EXERCISES; i++) {
        day->exercises[i].duration = 0;
        day->exercises[i].calories = 0;
    }
    day->day = 0;
}

void add_exercise(struct Day* day, char* name, int duration, int calories) {
    if (day->day > MAX_DAYS) {
        printf("Error: Cannot add exercise to a day beyond %d days.\n", MAX_DAYS);
        return;
    }
    if (day->exercises[day->day].duration > 0) {
        printf("Error: Exercise already added for this day.\n");
        return;
    }
    strcpy(day->exercises[day->day].name, name);
    day->exercises[day->day].duration = duration;
    day->exercises[day->day].calories = calories;
    day->day++;
}

void print_day(struct Day* day) {
    printf("Day %d:\n", day->day);
    for (int i = 0; i < day->day; i++) {
        printf("Exercise: %s\nDuration: %d minutes\nCalories: %d\n", day->exercises[i].name, day->exercises[i].duration, day->exercises[i].calories);
    }
}

int main() {
    struct Day day;
    initialize_day(&day);
    int choice;
    while (1) {
        printf("1. Add exercise\n2. Print day\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char name[50];
                int duration, calories;
                printf("Enter exercise name: ");
                scanf("%s", name);
                printf("Enter duration (in minutes): ");
                scanf("%d", &duration);
                printf("Enter calories burned: ");
                scanf("%d", &calories);
                add_exercise(&day, name, duration, calories);
                break;
            case 2:
                print_day(&day);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}