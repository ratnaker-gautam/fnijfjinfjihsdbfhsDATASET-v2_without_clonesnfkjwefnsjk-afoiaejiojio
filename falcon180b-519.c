//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

struct date {
    int day;
    int month;
    int year;
};

struct date parse_date(char* date_string) {
    struct date date;
    char* token;
    char* copy = strdup(date_string);
    int count = 0;

    token = strtok(copy, " ");
    if (token == NULL) {
        free(copy);
        return date;
    }

    date.day = atoi(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        free(copy);
        return date;
    }

    date.month = atoi(token);
    token = strtok(NULL, " ");
    if (token == NULL) {
        free(copy);
        return date;
    }

    date.year = atoi(token);
    free(copy);
    return date;
}

char* format_date(struct date date) {
    char* formatted_date;
    char* month_name;

    switch (date.month) {
        case 1:
            month_name = "January";
            break;
        case 2:
            month_name = "February";
            break;
        case 3:
            month_name = "March";
            break;
        case 4:
            month_name = "April";
            break;
        case 5:
            month_name = "May";
            break;
        case 6:
            month_name = "June";
            break;
        case 7:
            month_name = "July";
            break;
        case 8:
            month_name = "August";
            break;
        case 9:
            month_name = "September";
            break;
        case 10:
            month_name = "October";
            break;
        case 11:
            month_name = "November";
            break;
        case 12:
            month_name = "December";
            break;
        default:
            month_name = "Invalid month";
            break;
    }

    formatted_date = malloc(MAX_LENGTH * sizeof(char));
    sprintf(formatted_date, "%s %d, %d", month_name, date.day, date.year);
    return formatted_date;
}

int main() {
    char input_buffer[MAX_LENGTH];
    char* token;
    struct date date;
    char* formatted_date;

    printf("Enter a date in the format 'dd mmm yyyy': ");
    fgets(input_buffer, MAX_LENGTH, stdin);

    date = parse_date(input_buffer);
    formatted_date = format_date(date);

    printf("Formatted date: %s\n", formatted_date);

    free(formatted_date);
    return 0;
}