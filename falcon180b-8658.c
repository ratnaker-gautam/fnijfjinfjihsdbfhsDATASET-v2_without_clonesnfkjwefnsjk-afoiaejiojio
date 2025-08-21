//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_MONTH_NAME_LEN 9
#define MAX_WEEKDAY_NAME_LEN 9

enum {
    JANUARY = 1,
    FEBRUARY,
    MARCH,
    APRIL,
    MAY,
    JUNE,
    JULY,
    AUGUST,
    SEPTEMBER,
    OCTOBER,
    NOVEMBER,
    DECEMBER
};

enum {
    SUNDAY = 0,
    MONDAY,
    TUESDAY,
    WEDNESDAY,
    THURSDAY,
    FRIDAY,
    SATURDAY
};

struct tm get_datetime(const char* input) {
    struct tm result = {0};
    strptime(input, "%Y-%m-%d %H:%M:%S", &result);
    return result;
}

const char* get_month_name(int month) {
    static char month_names[12][MAX_MONTH_NAME_LEN] = {
        "January", "February", "March", "April", "May", "June", "July",
        "August", "September", "October", "November", "December"
    };
    return month_names[month];
}

const char* get_weekday_name(int weekday) {
    static char weekday_names[7][MAX_WEEKDAY_NAME_LEN] = {
        "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
    };
    return weekday_names[weekday];
}

void print_date(struct tm* date) {
    printf("%s, %d %s %d %02d:%02d:%02d\n",
        get_weekday_name(date->tm_wday),
        date->tm_mday,
        get_month_name(date->tm_mon + 1),
        date->tm_year + 1900,
        date->tm_hour,
        date->tm_min,
        date->tm_sec
    );
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <date>\n", argv[0]);
        return 1;
    }

    char* input = argv[1];
    struct tm date = get_datetime(input);

    if (date.tm_year < 1000 || date.tm_year > 9999) {
        printf("Invalid date.\n");
        return 1;
    }

    print_date(&date);

    return 0;
}