//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATE_LENGTH 100
#define MAX_MONTH_NAME_LENGTH 50
#define MAX_DAY_NAME_LENGTH 50

typedef struct {
    char* month;
    char* day;
} Date;

const char* months[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};

int main() {
    Date date;
    char input[MAX_DATE_LENGTH];

    printf("Enter a date in the format 'Month Day, Year': ");
    fgets(input, MAX_DATE_LENGTH, stdin);

    int year = 0, month = 0, day = 0;
    char* month_str = strtok(input, ",");
    char* day_str = strtok(NULL, ",");
    char* year_str = strtok(NULL, ",");

    if (month_str == NULL || day_str == NULL || year_str == NULL) {
        printf("Invalid date format.\n");
        return 1;
    }

    for (int i = 0; i < 12; i++) {
        if (strcmp(month_str, months[i]) == 0) {
            month = i + 1;
            break;
        }
    }

    if (month == 0) {
        printf("Invalid month.\n");
        return 1;
    }

    day = atoi(day_str);

    if (day < 1 || day > 31) {
        printf("Invalid day.\n");
        return 1;
    }

    year = atoi(year_str);

    if (year < 1000 || year > 9999) {
        printf("Invalid year.\n");
        return 1;
    }

    date.month = strdup(month_str);
    date.day = strdup(day_str);

    printf("Input date: %s %s, %d\n", month_str, day_str, year);
    printf("Formatted date: %s %s, %d\n", months[month - 1], date.day, year);

    free(date.month);
    free(date.day);

    return 0;
}