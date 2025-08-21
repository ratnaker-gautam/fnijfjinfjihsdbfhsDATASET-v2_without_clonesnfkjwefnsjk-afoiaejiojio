//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_YEARS 5000

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    Date time;
    char* event_description;
} TimeTravelEntry;

typedef struct {
    TimeTravelEntry entries[MAX_YEARS];
    int entry_count;
} TimeTravelLog;

void initialize_log(TimeTravelLog* log) {
    log->entry_count = 0;
}

void add_entry(TimeTravelLog* log, int year, int month, int day, const char* event_description) {
    if (log->entry_count >= MAX_YEARS) {
        printf("Time travel log is full!\n");
        return;
    }
    log->entries[log->entry_count].time.year = year;
    log->entries[log->entry_count].time.month = month;
    log->entries[log->entry_count].time.day = day;
    log->entries[log->entry_count].event_description = strdup(event_description);
    log->entry_count++;
}

void print_log(TimeTravelLog* log) {
    printf("=== Time Travel Log ===\n");
    for (int i = 0; i < log->entry_count; i++) {
        printf("%02d/%02d/%04d : %s\n", log->entries[i].time.day, log->entries[i].time.month, log->entries[i].time.year, log->entries[i].event_description);
    }
}

void free_log(TimeTravelLog* log) {
    for (int i = 0; i < log->entry_count; i++) {
        free(log->entries[i].event_description);
    }
}

void travel_to_year(int year, TimeTravelLog* log) {
    printf("Time traveling to the year %d...\n", year);
    // Simulate the travel process
    int current_year = log->entry_count > 0 ? log->entries[log->entry_count - 1].time.year : 2023;
    if (year > current_year) {
        printf("Future travel not yet implemented!\n");
    } else {
        printf("Welcome to the past...\n");
    }
}

int main() {
    TimeTravelLog log;
    initialize_log(&log);
    
    // Adding some historical events
    add_entry(&log, 2023, 10, 15, "Discovered Time Travel");
    add_entry(&log, 1776, 7, 4, "Signing of the Declaration of Independence");
    add_entry(&log, 1066, 10, 14, "Battle of Hastings");
    add_entry(&log, 1969, 7, 20, "First Moon Landing");

    // Print the log of entries
    print_log(&log);

    // Simulate traveling through time
    travel_to_year(1776, &log);
    travel_to_year(2025, &log); // Future travel
    
    // Free allocated memory
    free_log(&log);
    
    return 0;
}