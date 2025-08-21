//Code Llama-13B DATASET v1.0 Category: Time Travel Simulator ; Style: medieval
/*
 * Time Travel Simulator
 * A medieval-style C program to demonstrate time travel
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_STEPS 1000

// Structure to represent a time step
typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} TimeStep;

// Function to print a time step
void print_time_step(TimeStep ts) {
    printf("%d-%02d-%02d %02d:%02d:%02d\n", ts.year, ts.month, ts.day, ts.hour, ts.minute, ts.second);
}

// Function to move forward in time
void move_forward(TimeStep *ts) {
    ts->second++;
    if (ts->second == 60) {
        ts->second = 0;
        ts->minute++;
        if (ts->minute == 60) {
            ts->minute = 0;
            ts->hour++;
            if (ts->hour == 24) {
                ts->hour = 0;
                ts->day++;
                if (ts->day == 31) {
                    ts->day = 0;
                    ts->month++;
                    if (ts->month == 12) {
                        ts->month = 0;
                        ts->year++;
                    }
                }
            }
        }
    }
}

// Function to move backward in time
void move_backward(TimeStep *ts) {
    if (ts->second == 0) {
        ts->second = 59;
        if (ts->minute == 0) {
            ts->minute = 59;
            if (ts->hour == 0) {
                ts->hour = 23;
                if (ts->day == 0) {
                    ts->day = 30;
                    if (ts->month == 0) {
                        ts->month = 11;
                        ts->year--;
                    }
                }
            }
        }
    }
    ts->second--;
}

int main() {
    // Initialize the current time step
    TimeStep current;
    current.year = 1999;
    current.month = 12;
    current.day = 31;
    current.hour = 23;
    current.minute = 59;
    current.second = 59;

    // Print the current time step
    print_time_step(current);

    // Move forward in time
    for (int i = 0; i < MAX_STEPS; i++) {
        move_forward(&current);
        print_time_step(current);
    }

    // Move backward in time
    for (int i = 0; i < MAX_STEPS; i++) {
        move_backward(&current);
        print_time_step(current);
    }

    return 0;
}