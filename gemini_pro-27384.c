//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Create a structure to represent a date.
typedef struct {
  int year;
  int month;
  int day;
} Date;

// Get the current date and time.
void get_current_date(Date *date) {
  time_t current_time;
  struct tm *current_tm;

  // Get the current time.
  current_time = time(NULL);

  // Convert the current time to a tm structure.
  current_tm = localtime(&current_time);

  // Set the date fields in the Date structure.
  date->year = current_tm->tm_year + 1900;
  date->month = current_tm->tm_mon + 1;
  date->day = current_tm->tm_mday;
}

// Convert a Date structure to a string.
char *date_to_string(Date *date) {
  char *date_string;

  // Allocate memory for the date string.
  date_string = malloc(11);

  // Format the date string.
  sprintf(date_string, "%04d-%02d-%02d", date->year, date->month, date->day);

  // Return the date string.
  return date_string;
}

// Convert a string to a Date structure.
Date *string_to_date(char *date_string) {
  Date *date;

  // Allocate memory for the Date structure.
  date = malloc(sizeof(Date));

  // Parse the date string.
  sscanf(date_string, "%04d-%02d-%02d", &date->year, &date->month, &date->day);

  // Return the Date structure.
  return date;
}

// Main function.
int main() {
  Date *date;
  char *date_string;

  // Get the current date.
  date = malloc(sizeof(Date));
  get_current_date(date);

  // Convert the Date structure to a string.
  date_string = date_to_string(date);

  // Print the date string.
  printf("Current date: %s\n", date_string);

  // Free the memory allocated for the date string.
  free(date_string);

  // Convert the date string back to a Date structure.
  date = string_to_date(date_string);

  // Print the Date structure.
  printf("Date structure: %d-%d-%d\n", date->year, date->month, date->day);

  // Free the memory allocated for the Date structure.
  free(date);

  return 0;
}