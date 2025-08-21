//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_DAYS_IN_WEEK 7
#define STEPS_PER_KM 1000
#define CALORIES_PER_KM 0.25

typedef struct {
    int steps;
    float distance;
    float calories;
    time_t timestamp;
} DayData;

DayData days[MAX_DAYS_IN_WEEK];
int current_day = 0;

void display_menu();
void add_day_data();
void view_current_day_stats();
void view_week_stats();

int main() {
    int choice;

    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_day_data();
                break;
            case 2:
                view_current_day_stats();
                break;
            case 3:
                view_week_stats();
                break;
            case 0:
                exit(0);
            default:
                printf("Invalid choice!\n");
                break;
        }
    }

    return 0;
}

void display_menu() {
    printf("\nFitness Tracker\n");
    printf("-----------------\n");
    printf("1. Add new day data\n");
    printf("2. View current day stats\n");
    printf("3. View week stats\n");
    printf("0. Exit\n");
}

void add_day_data() {
    time_t new_time;
    int steps;

    current_day = (current_day + 1) % MAX_DAYS_IN_WEEK;

    time(&new_time);
    days[current_day].timestamp = new_time;

    printf("Enter number of steps taken today: ");
    scanf("%d", &steps);

    days[current_day].steps = steps;

    days[current_day].distance = (float) steps / STEPS_PER_KM;
    days[current_day].calories = days[current_day].distance * CALORIES_PER_KM;

    printf("Data for day %d added successfully!\n", current_day + 1);
}

void view_current_day_stats() {
    time_t current_time;
    int day;

    time(&current_time);

    day = current_day;

    if (days[day].steps == 0) {
        printf("No data available for day %d.\n", day + 1);
        return;
    }

    printf("\nCurrent Day Stats for Day %d\n", day + 1);
    printf("----------------------------\n");
    printf("Steps: %d\n", days[day].steps);
    printf("Distance: %.2f km\n", days[day].distance);
    printf("Calories Burned: %.2f calories\n", days[day].calories);
    printf("Date: %s\n", ctime(&days[day].timestamp));
}

void view_week_stats() {
    int total_steps = 0, total_calories = 0, i;

    printf("\nWeek Stats\n");
    printf("----------\n");

    for (i = 0; i < MAX_DAYS_IN_WEEK; i++) {
        if (days[i].steps != 0) {
            total_steps += days[i].steps;
            total_calories += days[i].calories;

            printf("Day %d: Steps - %d, Distance - %.2f km, Calories - %.2f calories\n", i + 1, days[i].steps, days[i].distance, days[i].calories);
        }
    }

    printf("\nTotal Steps for the Week: %d\n", total_steps);
    printf("Total Distance Covered: %.2f km\n", total_steps / STEPS_PER_KM);
    printf("Total Calories Burned: %.2f calories\n", total_calories);
}