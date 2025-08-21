//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

// Function to check if a given year is a leap year
int isLeapYear(int year) {
    if (year % 4 == 0 && year % 100!= 0 || year % 400 == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to convert a given string to a date format
int convertStringToDate(char *dateString, int *year, int *month, int *day) {
    char *token;
    int count = 0;
    token = strtok(dateString, " ");
    while (token!= NULL) {
        if (count == 0) {
            *year = atoi(token);
        } else if (count == 1) {
            *month = atoi(token);
        } else if (count == 2) {
            *day = atoi(token);
        }
        count++;
        token = strtok(NULL, " ");
    }
    if (count!= 3) {
        return 0;
    }
    if (!isLeapYear(*year)) {
        if (*month > 12) {
            return 0;
        }
    } else {
        if (*month > 13) {
            return 0;
        }
    }
    if (*day > 31) {
        return 0;
    }
    return 1;
}

// Function to convert a given date to a string format
void convertDateToString(int year, int month, int day, char *dateString) {
    if (month < 10) {
        sprintf(dateString, "0%d", month);
    } else {
        sprintf(dateString, "%d", month);
    }
    if (day < 10) {
        sprintf(dateString + strlen(dateString), "0%d", day);
    } else {
        sprintf(dateString + strlen(dateString), "%d", day);
    }
    sprintf(dateString + strlen(dateString), " %d", year);
}

// Function to prompt the user for a date string input
int getUserInput(char *dateString) {
    printf("Enter a date in the format 'YYYY MM DD': ");
    fgets(dateString, 100, stdin);
    return 1;
}

int main(void) {
    char dateString[100];
    int year, month, day;
    if (getUserInput(dateString)) {
        if (convertStringToDate(dateString, &year, &month, &day)) {
            printf("Valid date: %d-%02d-%02d\n", year, month, day);
            convertDateToString(year, month, day, dateString);
            printf("Date in string format: %s\n", dateString);
        } else {
            printf("Invalid date\n");
        }
    }
    return 0;
}