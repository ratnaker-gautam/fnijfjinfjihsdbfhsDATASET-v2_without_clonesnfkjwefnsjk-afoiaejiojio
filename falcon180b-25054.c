//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 100

// Function to check if a string is a valid date
bool isValidDate(char* date) {
    struct tm tm;
    strptime(date, "%d-%m-%Y", &tm);
    if (tm.tm_year < 1900 || tm.tm_year > 2100) {
        return false;
    }
    if (tm.tm_mon < 1 || tm.tm_mon > 12) {
        return false;
    }
    if (tm.tm_mday < 1 || tm.tm_mday > 31) {
        return false;
    }
    return true;
}

// Function to convert a string to a date
time_t stringToDate(char* date) {
    struct tm tm;
    strptime(date, "%d-%m-%Y", &tm);
    return mktime(&tm);
}

// Function to convert a date to a string
void dateToString(time_t date, char* str) {
    struct tm* tm = localtime(&date);
    strftime(str, MAX_INPUT_SIZE, "%d-%m-%Y", tm);
}

// Function to convert a date to a natural language format
void dateToNaturalLanguage(time_t date) {
    struct tm* tm = localtime(&date);
    printf("Today is %s.\n", ctime(&date));
}

int main() {
    char input[MAX_INPUT_SIZE];
    printf("Enter a date in the format DD-MM-YYYY: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    if (isValidDate(input)) {
        time_t date = stringToDate(input);
        dateToNaturalLanguage(date);
    } else {
        printf("Invalid date.\n");
    }
    return 0;
}