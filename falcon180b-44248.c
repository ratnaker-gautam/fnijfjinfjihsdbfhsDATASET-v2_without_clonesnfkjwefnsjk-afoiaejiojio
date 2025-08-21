//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

struct tm get_date(char *date_str) {
    struct tm date = {0};
    int day, month, year;
    char *token;

    // extract day
    token = strtok(date_str, " ");
    if (token == NULL || strlen(token) == 0) {
        return date;
    }
    day = atoi(token);

    // extract month
    token = strtok(NULL, " ");
    if (token == NULL || strlen(token) == 0) {
        return date;
    }
    month = atoi(token);

    // extract year
    token = strtok(NULL, " ");
    if (token == NULL || strlen(token) == 0) {
        return date;
    }
    year = atoi(token);

    // set date fields
    date.tm_mday = day;
    date.tm_mon = month - 1;
    date.tm_year = year - 1900;
    date.tm_isdst = -1;

    return date;
}

void print_date(struct tm date) {
    char day_str[10], month_str[10];
    strftime(day_str, sizeof(day_str), "%d", &date);
    strftime(month_str, sizeof(month_str), "%b", &date);
    printf("%s %s %d\n", day_str, month_str, date.tm_year + 1900);
}

int main() {
    char date_str[100];
    printf("Enter a date (dd/mm/yyyy): ");
    fgets(date_str, sizeof(date_str), stdin);
    struct tm date = get_date(date_str);
    if (date.tm_year == -1) {
        printf("Invalid date.\n");
    } else {
        print_date(date);
    }
    return 0;
}