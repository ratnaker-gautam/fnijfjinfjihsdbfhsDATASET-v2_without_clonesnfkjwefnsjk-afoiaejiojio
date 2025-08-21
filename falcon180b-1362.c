//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_LENGTH 100
#define ERROR_MESSAGE "Invalid input. Please enter a date in the format 'DD/MM/YYYY'."

int get_date(char* input, struct tm* date) {
    int day, month, year;
    char* token;

    token = strtok(input, "/");
    if (token == NULL) {
        printf("%s\n", ERROR_MESSAGE);
        return 0;
    }

    day = atoi(token);
    if (day < 1 || day > 31) {
        printf("%s\n", ERROR_MESSAGE);
        return 0;
    }

    token = strtok(NULL, "/");
    if (token == NULL) {
        printf("%s\n", ERROR_MESSAGE);
        return 0;
    }

    month = atoi(token);
    if (month < 1 || month > 12) {
        printf("%s\n", ERROR_MESSAGE);
        return 0;
    }

    token = strtok(NULL, "/");
    if (token == NULL) {
        printf("%s\n", ERROR_MESSAGE);
        return 0;
    }

    year = atoi(token);
    if (year < 1000 || year > 9999) {
        printf("%s\n", ERROR_MESSAGE);
        return 0;
    }

    date->tm_mday = day;
    date->tm_mon = month - 1;
    date->tm_year = year - 1900;
    date->tm_wday = 0;
    date->tm_yday = 0;
    date->tm_isdst = -1;

    return 1;
}

char* convert_date(struct tm* date) {
    char* result = malloc(MAX_LENGTH * sizeof(char));
    if (result == NULL) {
        printf("Memory error.\n");
        exit(1);
    }

    strftime(result, MAX_LENGTH, "%A, %B %e, %Y", date);

    return result;
}

int main() {
    char input[MAX_LENGTH];
    struct tm date;

    printf("Enter a date in the format 'DD/MM/YYYY': ");
    fgets(input, MAX_LENGTH, stdin);

    if (get_date(input, &date)) {
        char* result = convert_date(&date);
        printf("%s\n", result);
        free(result);
    }

    return 0;
}