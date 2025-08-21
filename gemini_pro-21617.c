//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Time travel simulator variables
int year, month, day, hour, minute, second;
char *current_time, *destination_time;

// Get current time
void get_current_time() {
  time_t rawtime;
  struct tm *timeinfo;

  time(&rawtime);
  timeinfo = localtime(&rawtime);

  year = timeinfo->tm_year + 1900; // +1900 because tm_year is the number of years since 1900
  month = timeinfo->tm_mon + 1; // +1 because tm_mon is the number of months since January, which is 0
  day = timeinfo->tm_mday;
  hour = timeinfo->tm_hour;
  minute = timeinfo->tm_min;
  second = timeinfo->tm_sec;

  current_time = malloc(20);
  sprintf(current_time, "%d-%d-%d %d:%d:%d", year, month, day, hour, minute, second);
}

// Get destination time
void get_destination_time() {
  printf("Enter destination time (YYYY-MM-DD HH:MM:SS): ");
  scanf("%s", destination_time);
}

// Time travel
void time_travel() {
  // Convert destination time to epoch time
  struct tm tm;
  strptime(destination_time, "%Y-%m-%d %H:%M:%S", &tm);
  time_t destination_epoch = mktime(&tm);

  // Calculate time difference
  time_t time_difference = destination_epoch - time(NULL);

  // Time travel
  time_t new_time = time(NULL) + time_difference;

  // Set new time
  struct timeval tv;
  tv.tv_sec = new_time;
  tv.tv_usec = 0;
  settimeofday(&tv, NULL);
}

// Main function
int main() {
  // Get current time
  get_current_time();

  // Print current time
  printf("Current time: %s\n", current_time);

  // Get destination time
  get_destination_time();

  // Time travel
  time_travel();

  // Get new current time
  get_current_time();

  // Print new current time
  printf("New current time: %s\n", current_time);

  return 0;
}