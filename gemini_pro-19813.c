//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_DATE_LEN 11 // Length of the longest valid date string: "31 Dec 9999"
#define MAX_MONTH_LEN 9 // Length of the longest valid month name: "December"

// Function to check if the given string is a valid date
int validateDate(char *date) {
    int day, month, year;

    // Check the length of the date string
    if (strlen(date) > MAX_DATE_LEN) {
        return 0; // Invalid date length
    }

    // Parse the date string into day, month, and year
    sscanf(date, "%d %s %d", &day, month, &year);

    // Check if the day is valid
    if (day < 1 || day > 31) {
        return 0; // Invalid day
    }

    // Check if the month is valid
    if (month < 1 || month > 12) {
        return 0; // Invalid month
    }

    // Check if the year is valid
    if (year < 1 || year > 9999) {
        return 0; // Invalid year
    }

    // Return 1 if the date is valid, 0 otherwise
    return 1;
}

// Function to convert a date string to a Julian day number
long long dateToJulianDay(char *date) {
    int day, month, year;

    // Parse the date string into day, month, and year
    sscanf(date, "%d %s %d", &day, month, &year);

    // Calculate the Julian day number
    long long julianDay = (long long)(day - 32075) + 1461 * (long long)(year + 4800 + (month - 14) / 12) / 4 + 367 * (long long)(month - 2 - (month - 14) / 12 * 12) / 12 - 3 * ((year + 4900 + (month - 14) / 12) / 100) / 4 + 1;

    // Return the Julian day number
    return julianDay;
}

// Function to convert a Julian day number to a date string
void julianDayToDate(long long julianDay, char *date) {
    int day, month, year;

    // Calculate the year
    year = (int)((julianDay - 1 - 1461 * (julianDay / 1461)) / 365 - 4800);

    // Calculate the month
    month = (int)((julianDay - 1 - 1461 * (julianDay / 1461)) % 365 + 306) / 30.6;

    // Calculate the day
    day = (int)(julianDay - 1 - 1461 * (julianDay / 1461) - 365 * (year - 1) - 30.6 * (month - 1) + 1);

    // Format the date string
    sprintf(date, "%d %s %d", day, month, year);
}

// Main function
int main() {
    // Get the input date string
    char date[MAX_DATE_LEN + 1];
    printf("Enter a date in the format \"dd mm yyyy\": ");
    scanf("%s", date);

    // Validate the input date string
    if (!validateDate(date)) {
        printf("Invalid date. Please try again.\n");
        return 1; // Exit the program
    }

    // Convert the input date string to a Julian day number
    long long julianDay = dateToJulianDay(date);

    // Convert the Julian day number to a date string
    char newDate[MAX_DATE_LEN + 1];
    julianDayToDate(julianDay, newDate);

    // Print the converted date string
    printf("The converted date is: %s\n", newDate);

    return 0; // Exit the program
}