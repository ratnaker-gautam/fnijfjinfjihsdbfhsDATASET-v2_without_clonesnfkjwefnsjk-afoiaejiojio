//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define TIME_SCALE 1000000

typedef struct {
    int day;
    int month;
    int year;
} date_t;

date_t current_date = { .day = 1, .month = 1, .year = 2022 };

void print_date(date_t date) {
    printf("%d-%02d-%02d\n", date.year, date.month, date.day);
}

void travel_back_in_time(date_t* date, int days) {
    date_t previous_date = *date;
    int total_days = 0;

    while (total_days < days) {
        if (previous_date.day == 1) {
            if (previous_date.month == 1 && previous_date.year > 1) {
                previous_date.year--;
                previous_date.month = 12;
                previous_date.day = 31;
            } else if (previous_date.month > 1) {
                previous_date.month--;
                int days_in_month = 0;

                switch (previous_date.month) {
                    case 2: days_in_month = (previous_date.year % 4 == 0 && previous_date.year % 100 != 0) || (previous_date.year % 400 == 0) ? 29 : 28;
                        break;
                    case 4: case 6: case 9: case 11: days_in_month = 30; break;
                    default: days_in_month = 31;
                }

                if (previous_date.day > days_in_month) {
                    previous_date.day = days_in_month;
                    total_days += (previous_date.day - 1);
                    previous_date.day = 1;
                    previous_date.month--;
                } else {
                    total_days += previous_date.day;
                    previous_date.day = 1;
                }
            } else {
                previous_date.day--;
            }
        } else {
            previous_date.day--;
            total_days++;
        }
    }

    *date = previous_date;
}

int main(void) {
    int days_to_travel_back = 100;
    int i;

    printf("Starting date: ");
    print_date(current_date);

    travel_back_in_time(&current_date, days_to_travel_back);
    printf("Date after traveling back %d days: ", days_to_travel_back);
    print_date(current_date);

    for (i = 0; i < days_to_travel_back * 2; i++) {
        travel_back_in_time(&current_date, 1);
        printf("Date %d days before the starting date: ", i + 1);
        print_date(current_date);
    }

    return EXIT_SUCCESS;
}