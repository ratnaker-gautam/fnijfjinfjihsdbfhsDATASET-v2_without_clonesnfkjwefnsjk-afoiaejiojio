//Code Llama-13B DATASET v1.0 Category: Time Travel Simulator ; Style: Donald Knuth
/*
 * Time Travel Simulator
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_YEARS 10000
#define MIN_YEAR 1900
#define MAX_YEAR 2099

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} datetime_t;

void print_date(datetime_t *date) {
    printf("%d-%d-%d %d:%d:%d", date->year, date->month, date->day, date->hour, date->minute, date->second);
}

int get_days_in_month(int month, int year) {
    int days = 0;
    switch (month) {
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            days = 31;
            break;
        case 4:
        case 6:
        case 9:
        case 11:
            days = 30;
            break;
        case 2:
            if (year % 4 == 0) {
                days = 29;
            } else {
                days = 28;
            }
            break;
        default:
            printf("Invalid month!");
            exit(1);
    }
    return days;
}

int get_days_in_year(int year) {
    int days = 0;
    for (int i = 1; i <= 12; i++) {
        days += get_days_in_month(i, year);
    }
    return days;
}

int main(void) {
    int year = 1900;
    int month = 1;
    int day = 1;
    int hour = 0;
    int minute = 0;
    int second = 0;

    while (year < MAX_YEAR) {
        printf("Current Date: ");
        print_date(&(datetime_t){year, month, day, hour, minute, second});
        printf("\n");

        // Move to the next second
        second++;
        if (second > 59) {
            second = 0;
            minute++;
        }
        if (minute > 59) {
            minute = 0;
            hour++;
        }
        if (hour > 23) {
            hour = 0;
            day++;
        }
        if (day > get_days_in_month(month, year)) {
            day = 1;
            month++;
        }
        if (month > 12) {
            month = 1;
            year++;
        }
        if (year > MAX_YEAR) {
            break;
        }

        // Sleep for 1 second
        sleep(1);
    }

    printf("Final Date: ");
    print_date(&(datetime_t){year, month, day, hour, minute, second});
    printf("\n");

    return 0;
}