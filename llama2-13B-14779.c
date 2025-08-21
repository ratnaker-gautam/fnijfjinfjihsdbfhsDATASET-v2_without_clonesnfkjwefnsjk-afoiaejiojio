//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define DAY_LENGTH 24 * 3600
#define MONTH_LENGTH 30 * DAY_LENGTH
#define YEAR_LENGTH 12 * MONTH_LENGTH

// Structure to store a day's entry
typedef struct {
    char date[10];  // Date in the format "YYYY-MM-DD"
    char entry[100];  // Entry for the day
} day_entry_t;

// Array to store all the days
day_entry_t days[YEAR_LENGTH];

// Function to add a new entry for a day
void add_entry(day_entry_t *day, char *entry) {
    strcpy(day->entry, entry);
}

// Function to print all the entries for a day
void print_day(day_entry_t *day) {
    printf("%s: %s\n", day->date, day->entry);
}

// Function to print all the entries for a month
void print_month(day_entry_t *days, int month) {
    int i, j;
    for (i = 0; i < month; i++) {
        for (j = 0; j < DAY_LENGTH; j++) {
            print_day(&days[i * DAY_LENGTH + j]);
        }
    }
}

// Function to print all the entries for a year
void print_year(day_entry_t *days) {
    int i, j;
    for (i = 0; i < 12; i++) {
        for (j = 0; j < MONTH_LENGTH; j++) {
            print_month(&days[i * MONTH_LENGTH + j], i);
        }
    }
}

int main() {
    // Initialize the array of days
    for (int i = 0; i < YEAR_LENGTH; i++) {
        days[i].date[0] = 0;
        days[i].entry[0] = 0;
    }

    // Add some entries
    add_entry(&days[0], "Woke up late, again");
    add_entry(&days[1], "Went to work, yay!");
    add_entry(&days[2], "Lunch with John, discussed project");
    add_entry(&days[3], "Meeting with boss, got yelled at");
    add_entry(&days[4], "Went to the gym, felt good");
    add_entry(&days[5], "Dinner with friends, had fun");

    // Print all the entries for the current month
    int current_month = 3;  // March
    print_month(days, current_month);

    // Print all the entries for the current year
    int current_year = 2023;  // 2023
    print_year(days);

    return 0;
}