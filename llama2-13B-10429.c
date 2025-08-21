//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define DAY_LENGTH 24 * 60 * 60
#define WEEK_LENGTH 7 * DAY_LENGTH
#define MONTH_LENGTH 30 * DAY_LENGTH
#define YEAR_LENGTH 365 * DAY_LENGTH

typedef struct {
    int day;
    int month;
    int year;
} date_t;

date_t today;

void init_date(void) {
    today.day = 1;
    today.month = 1;
    today.year = 2022;
}

void add_day(void) {
    today.day++;
    if (today.day >= DAY_LENGTH) {
        today.day = 1;
        today.month++;
        if (today.month >= MONTH_LENGTH) {
            today.month = 1;
            today.year++;
        }
    }
}

void add_week(void) {
    today.day = (today.day + 6) % WEEK_LENGTH;
}

void add_month(void) {
    today.day = 1;
    today.month++;
}

void add_year(void) {
    today.year++;
}

void display_date(void) {
    printf("Today is: %d-%d-%d\n", today.day, today.month, today.year);
}

int main(void) {
    init_date();

    while (1) {
        add_day();
        add_week();
        add_month();
        add_year();
        display_date();
    }

    return 0;
}