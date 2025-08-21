//MISTRAL-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

struct jolly_date {
    int day;
    int month;
    int year;
};

void parse_jolly_date(const char* date_str, struct jolly_date* date) {
    int day, month, year;
    int pos = 0;
    char month_name[13];

    // Skip leading spaces
    while (isspace(*date_str)) {
        date_str++;
    }

    // Parse day
    day = 0;
    while (isdigit(*date_str)) {
        day = 10 * day + (*date_str - '0');
        date_str++;
    }

    // Parse month name
    strncpy(month_name, date_str, 12);
    month_name[12] = '\0';
    month = 0;
    if (strcmp(month_name, "January") == 0) {
        month = 1;
    } else if (strcmp(month_name, "February") == 0) {
        month = 2;
    } else if (strcmp(month_name, "March") == 0) {
        month = 3;
    } else if (strcmp(month_name, "April") == 0) {
        month = 4;
    } else if (strcmp(month_name, "May") == 0) {
        month = 5;
    } else if (strcmp(month_name, "June") == 0) {
        month = 6;
    } else if (strcmp(month_name, "July") == 0) {
        month = 7;
    } else if (strcmp(month_name, "August") == 0) {
        month = 8;
    } else if (strcmp(month_name, "September") == 0) {
        month = 9;
    } else if (strcmp(month_name, "October") == 0) {
        month = 10;
    } else if (strcmp(month_name, "November") == 0) {
        month = 11;
    } else if (strcmp(month_name, "December") == 0) {
        month = 12;
    } else {
        fprintf(stderr, "Invalid month name: %s\n", month_name);
        exit(EXIT_FAILURE);
    }

    // Parse year
    year = 0;
    while (isdigit(*date_str)) {
        year = 10 * year + (*date_str - '0');
        date_str++;
    }

    date->day = day;
    date->month = month;
    date->year = year;
}

void print_iso_date(const struct jolly_date* date) {
    printf("%04d-%02d-%02d", date->year, date->month, date->day);
}

int main() {
    const char* input = " 23 January nineteen hundred and sixteen ";
    struct jolly_date date;

    parse_jolly_date(input, &date);
    print_iso_date(&date);

    return EXIT_SUCCESS;
}