//Code Llama-13B DATASET v1.0 Category: Time Travel Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_YEARS 1000

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} Time;

void print_time(Time t) {
    printf("%d-%d-%d %d:%d:%d\n", t.year, t.month, t.day, t.hour, t.minute, t.second);
}

int get_days_in_month(int year, int month) {
    if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12) {
        return 31;
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    } else if (month == 2) {
        if (year % 4 == 0) {
            return 29;
        } else {
            return 28;
        }
    } else {
        return -1;
    }
}

void add_time(Time *t, int years, int months, int days, int hours, int minutes, int seconds) {
    t->year += years;
    t->month += months;
    t->day += days;
    t->hour += hours;
    t->minute += minutes;
    t->second += seconds;

    // handle month overflow
    while (t->month > 12) {
        t->month -= 12;
        t->year++;
    }

    // handle year overflow
    while (t->year > MAX_YEARS) {
        t->year -= MAX_YEARS;
    }

    // handle day overflow
    int days_in_month = get_days_in_month(t->year, t->month);
    while (t->day > days_in_month) {
        t->day -= days_in_month;
        t->month++;
        days_in_month = get_days_in_month(t->year, t->month);
    }

    // handle hour overflow
    while (t->hour > 23) {
        t->hour -= 24;
        t->day++;
    }

    // handle minute overflow
    while (t->minute > 59) {
        t->minute -= 60;
        t->hour++;
    }

    // handle second overflow
    while (t->second > 59) {
        t->second -= 60;
        t->minute++;
    }
}

int main() {
    Time start_time;
    start_time.year = 2022;
    start_time.month = 1;
    start_time.day = 1;
    start_time.hour = 0;
    start_time.minute = 0;
    start_time.second = 0;

    printf("Current time: ");
    print_time(start_time);

    int years = 100;
    int months = 5;
    int days = 25;
    int hours = 12;
    int minutes = 30;
    int seconds = 15;

    printf("Adding %d years, %d months, %d days, %d hours, %d minutes, and %d seconds to the current time...\n", years, months, days, hours, minutes, seconds);
    add_time(&start_time, years, months, days, hours, minutes, seconds);
    printf("New time: ");
    print_time(start_time);

    return 0;
}