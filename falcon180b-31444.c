//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 100
#define MAX_USER_LENGTH 50
#define MAX_DATE_LENGTH 20

typedef struct {
    char user[MAX_USER_LENGTH];
    char date[MAX_DATE_LENGTH];
    int steps;
    int calories;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* user, char* date, int steps, int calories) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].user, user, MAX_USER_LENGTH);
    strncpy(entries[num_entries].date, date, MAX_DATE_LENGTH);
    entries[num_entries].steps = steps;
    entries[num_entries].calories = calories;

    num_entries++;
}

void display_entries() {
    printf("User\tDate\tSteps\tCalories\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%d\t%d\n", entries[i].user, entries[i].date, entries[i].steps, entries[i].calories);
    }
}

void calculate_totals() {
    int total_steps = 0;
    int total_calories = 0;

    for (int i = 0; i < num_entries; i++) {
        total_steps += entries[i].steps;
        total_calories += entries[i].calories;
    }

    printf("Total Steps: %d\n", total_steps);
    printf("Total Calories: %d\n", total_calories);
}

int main() {
    srand(time(NULL));

    char* users[] = {"Alice", "Bob", "Charlie", "David", "Eve", "Frank"};
    char* dates[] = {"2021-01-01", "2021-01-02", "2021-01-03", "2021-01-04", "2021-01-05", "2021-01-06"};

    for (int i = 0; i < 6; i++) {
        int steps = rand() % 10000 + 1;
        int calories = rand() % 500 + 1;

        add_entry(users[i % 6], dates[i % 6], steps, calories);
    }

    display_entries();
    calculate_totals();

    return 0;
}