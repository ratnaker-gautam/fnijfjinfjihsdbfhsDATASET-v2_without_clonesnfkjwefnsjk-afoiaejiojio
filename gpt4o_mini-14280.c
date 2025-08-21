//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100

const char *months[] = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

int monthToNumber(const char *month) {
    for (int i = 0; i < 12; i++) {
        if (strcasecmp(month, months[i]) == 0) {
            return i + 1;
        }
    }
    return -1; // Month not found
}

int isNumber(const char *str) {
    for (int i = 0; str[i]; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

void parseDate(const char *input, int *year, int *month, int *day, int index) {
    if (input[index] == '\0') return; // Base case: reach end of string

    // Ignore leading spaces
    while (input[index] == ' ') index++;

    // Check for day
    char dayString[10] = {0};
    int dayIndex = 0;

    while (isdigit(input[index]) || input[index] == ' ') {
        if (isdigit(input[index])) {
            dayString[dayIndex++] = input[index];
        }
        index++;
    }
    dayString[dayIndex] = '\0'; // Null terminate the day string
    *day = (dayIndex > 0) ? atoi(dayString) : 0;

    // Ignore spaces after day
    while (input[index] == ' ') index++;

    // Check for month
    char monthString[20] = {0};
    dayIndex = 0;
    while (isalpha(input[index]) || input[index] == ' ') {
        monthString[dayIndex++] = input[index];
        index++;
    }
    monthString[dayIndex] = '\0'; // Null terminate the month string

    // Convert month name to number
    *month = monthToNumber(monthString);

    // Ignore spaces after month
    while (input[index] == ' ') index++;

    // Check for year
    char yearString[10] = {0};
    dayIndex = 0;
    while (isdigit(input[index])) {
        yearString[dayIndex++] = input[index];
        index++;
    }
    yearString[dayIndex] = '\0'; // Null terminate the year string
    *year = (dayIndex > 0) ? atoi(yearString) : 0;

    // Recursive call dealing with additional date formats if they exist
    parseDate(input, year, month, day, index);
}

void convertDate(const char *input) {
    int year = 0, month = 0, day = 0;
    
    parseDate(input, &year, &month, &day, 0);
    
    if (year > 0 && month > 0 && day > 0) {
        printf("Converted Date: %04d-%02d-%02d\n", year, month, day);
    } else {
        printf("Invalid date format or values!\n");
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter a date in natural language format (e.g., 'March 15, 2023'): ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    
    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    convertDate(input);
    
    return 0;
}