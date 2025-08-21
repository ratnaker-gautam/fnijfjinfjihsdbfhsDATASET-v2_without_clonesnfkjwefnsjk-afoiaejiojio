//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_DATE_LENGTH 100

struct tm parse_date(char *date_str) {
    struct tm tm = {0};
    char *ptr;
    int year, month, day;

    ptr = strtok(date_str, " ");
    if (ptr == NULL) {
        return tm;
    }

    year = atoi(ptr);
    ptr = strtok(NULL, " ");

    if (ptr == NULL) {
        return tm;
    }

    month = atoi(ptr);
    ptr = strtok(NULL, " ");

    if (ptr == NULL) {
        return tm;
    }

    day = atoi(ptr);

    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;

    return tm;
}

char *format_date(struct tm tm) {
    char date_str[MAX_DATE_LENGTH];
    strftime(date_str, MAX_DATE_LENGTH, "%B %d, %Y", &tm);
    return strdup(date_str);
}

int main() {
    char input_date[MAX_DATE_LENGTH];
    char *formatted_date;

    printf("Enter a date (MM/DD/YYYY): ");
    fgets(input_date, MAX_DATE_LENGTH, stdin);

    struct tm tm = parse_date(input_date);
    if (tm.tm_year == -1) {
        printf("Invalid date format.\n");
        return 1;
    }

    formatted_date = format_date(tm);
    printf("Formatted date: %s\n", formatted_date);

    free(formatted_date);
    return 0;
}