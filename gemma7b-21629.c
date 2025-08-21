//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#define MAX_DATE_LEN 20

typedef struct Date {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} Date;

Date convert_string_to_date(char *date_str) {
    Date date;
    char *month_str;
    char *day_str;
    char *hour_str;
    char *minute_str;
    char *second_str;

    date.year = atoi(strtok(date_str, "-"));
    month_str = strtok(NULL, "-");
    date.month = atoi(month_str);
    day_str = strtok(NULL, "-");
    date.day = atoi(day_str);

    if (strlen(hour_str) > 0) {
        hour_str = strtok(NULL, ":");
        date.hour = atoi(hour_str);
    }

    if (strlen(minute_str) > 0) {
        minute_str = strtok(NULL, ":");
        date.minute = atoi(minute_str);
    }

    if (strlen(second_str) > 0) {
        second_str = strtok(NULL, ":");
        date.second = atoi(second_str);
    }

    return date;
}

int main() {
    char date_str[] = "2023-04-01 12:00:00";
    Date date = convert_string_to_date(date_str);

    printf("Date: %d-%d-%d, %d:%d:%d\n", date.year, date.month, date.day, date.hour, date.minute, date.second);

    return 0;
}