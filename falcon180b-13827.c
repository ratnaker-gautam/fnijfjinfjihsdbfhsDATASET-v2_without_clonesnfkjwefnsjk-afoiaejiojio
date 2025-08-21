//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_LENGTH 100

struct tm parseDate(char *dateString);
int isLeapYear(int year);
int getDaysInMonth(int month, int year);

int main(void) {
    char input[MAX_INPUT_LENGTH];
    printf("Enter a date in the format of 'MM/DD/YYYY': ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    struct tm date = parseDate(input);
    printf("The date is: %s\n", asctime(&date));
    return 0;
}

struct tm parseDate(char *dateString) {
    struct tm date;
    memset(&date, 0, sizeof(struct tm));
    int day, month, year;
    char *delimiter = "/";
    char *token = strtok(dateString, delimiter);
    if (token == NULL) {
        printf("Invalid date format!\n");
        exit(1);
    }
    month = atoi(token);
    token = strtok(NULL, delimiter);
    if (token == NULL) {
        printf("Invalid date format!\n");
        exit(1);
    }
    day = atoi(token);
    token = strtok(NULL, delimiter);
    if (token == NULL) {
        printf("Invalid date format!\n");
        exit(1);
    }
    year = atoi(token);
    if (month < 1 || month > 12 || day < 1 || day > 31) {
        printf("Invalid date format!\n");
        exit(1);
    }
    if (year < 1900 || year > 2099) {
        printf("Invalid date format!\n");
        exit(1);
    }
    date.tm_year = year - 1900;
    date.tm_mon = month - 1;
    date.tm_mday = day;
    return date;
}

int isLeapYear(int year) {
    if (year % 4 == 0 && year % 100!= 0 || year % 400 == 0) {
        return 1;
    }
    return 0;
}

int getDaysInMonth(int month, int year) {
    switch (month) {
        case 2:
            if (isLeapYear(year)) {
                return 29;
            } else {
                return 28;
            }
        case 4:
        case 6:
        case 9:
        case 11:
            return 30;
        default:
            return 31;
    }
}