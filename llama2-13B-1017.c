//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DAY_LENGTH 24 * 60 * 60 // 24 hours x 60 minutes x 60 seconds
#define WEEK_LENGTH 7 * DAY_LENGTH // 7 days x 24 hours x 60 minutes x 60 seconds

// Structure to store a day's entry
typedef struct {
  int hour; // Hour of the day (0-23)
  int minute; // Minute of the hour (0-59)
  int second; // Second of the minute (0-59)
  char entry[50]; // Entry for the day (max 50 characters)
} day_entry_t;

// Global variables to store current day and previous day
day_entry_t current_day;
day_entry_t previous_day;

// Function to print the current day's entry
void print_current_day() {
  printf("Current Day: %d:%02d:%02d %s\n", current_day.hour, current_day.minute, current_day.second, current_day.entry);
}

// Function to print the previous day's entry
void print_previous_day() {
  printf("Previous Day: %d:%02d:%02d %s\n", previous_day.hour, previous_day.minute, previous_day.second, previous_day.entry);
}

// Function to increment current day and store previous day
void increment_day() {
  previous_day = current_day;
  current_day.hour = (current_day.hour + 1) % 24;
  current_day.minute = (current_day.minute + 1) % 60;
  current_day.second = (current_day.second + 1) % 60;
}

int main() {
  // Initialize current day and previous day
  current_day.hour = 0;
  current_day.minute = 0;
  current_day.second = 0;
  strcpy(current_day.entry, "");
  previous_day = current_day;

  // Main loop
  while (1) {
    // Print current day's entry
    print_current_day();

    // Increment current day
    increment_day();

    // Print previous day's entry
    print_previous_day();

    // Sleep for a day
    sleep(WEEK_LENGTH);
  }

  return 0;
}