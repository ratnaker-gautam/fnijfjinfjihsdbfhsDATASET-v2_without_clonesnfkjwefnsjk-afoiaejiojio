//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define the structure for the time machine
typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} TimeMachine;

// function to print the current time
void print_time(TimeMachine* time) {
    printf("Current time: %d-%d-%d %d:%d:%d\n", time->year, time->month, time->day, time->hour, time->minute, time->second);
}

// function to set the time
void set_time(TimeMachine* time, int year, int month, int day, int hour, int minute, int second) {
    time->year = year;
    time->month = month;
    time->day = day;
    time->hour = hour;
    time->minute = minute;
    time->second = second;
}

// function to travel through time
void time_travel(TimeMachine* time, int destination_year, int destination_month, int destination_day, int destination_hour, int destination_minute, int destination_second) {
    // calculate the time difference between the current time and the destination time
    int time_difference_seconds = (destination_year - time->year) * 365 * 24 * 60 * 60 + (destination_month - time->month) * 30 * 24 * 60 * 60 + (destination_day - time->day) * 24 * 60 * 60 + (destination_hour - time->hour) * 60 * 60 + (destination_minute - time->minute) * 60 + (destination_second - time->second);

    // update the current time
    time->year = destination_year;
    time->month = destination_month;
    time->day = destination_day;
    time->hour = destination_hour;
    time->minute = destination_minute;
    time->second = destination_second;

    // update the system time
    struct tm new_time = {0};
    new_time.tm_year = time->year - 1900;
    new_time.tm_mon = time->month - 1;
    new_time.tm_mday = time->day;
    new_time.tm_hour = time->hour;
    new_time.tm_min = time->minute;
    new_time.tm_sec = time->second;
    mktime(&new_time);
}

int main() {
    // initialize the time machine
    TimeMachine time = {2021, 7, 1, 12, 0, 0};

    // print the current time
    print_time(&time);

    // set the destination time
    time_travel(&time, 2050, 1, 1, 0, 0, 0);

    // print the new time
    print_time(&time);

    return 0;
}