//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_LENGTH 100
#define DATE_FORMAT_LENGTH 20

// Structure to hold the parsed date
typedef struct {
    int day;
    int month;
    int year;
} Date;

// Function prototypes
void parseDateInput(const char *input, Date *date);
void printFormattedDate(const Date *date);
int isLeapYear(int year);
int getDaysInMonth(int month, int year);
int validateDate(const Date *date);

int main() {
    char input[MAX_INPUT_LENGTH];
    Date date;

    printf("Welcome to the Natural Language Date Converter!\n");
    printf("Please enter a date in the format: 'day month year' (e.g., '3 January 2023'):\n");

    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character
        input[strcspn(input, "\n")] = 0;
        
        // Parse the date input
        parseDateInput(input, &date);
        
        // Validate the parsed date
        if (validateDate(&date)) {
            // Print the formatted date
            printFormattedDate(&date);
        } else {
            printf("The entered date is invalid. Please try again.\n");
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Function to parse the natural language date from the input string
void parseDateInput(const char *input, Date *date) {
    char monthName[20];
    char *token;

    // Initialize date structure
    date->day = 0;
    date->month = 0;
    date->year = 0;

    // Tokenize the input string
    token = strtok((char *)input, " ");
    if (token) {
        date->day = atoi(token);
    }
    
    token = strtok(NULL, " ");
    if (token) {
        strncpy(monthName, token, sizeof(monthName));
        monthName[sizeof(monthName)-1] = '\0'; // Ensuring null termination
    }

    token = strtok(NULL, " ");
    if (token) {
        date->year = atoi(token);
    }

    // Convert month name to number
    if (strcmp(monthName, "January") == 0) date->month = 1;
    else if (strcmp(monthName, "February") == 0) date->month = 2;
    else if (strcmp(monthName, "March") == 0) date->month = 3;
    else if (strcmp(monthName, "April") == 0) date->month = 4;
    else if (strcmp(monthName, "May") == 0) date->month = 5;
    else if (strcmp(monthName, "June") == 0) date->month = 6;
    else if (strcmp(monthName, "July") == 0) date->month = 7;
    else if (strcmp(monthName, "August") == 0) date->month = 8;
    else if (strcmp(monthName, "September") == 0) date->month = 9;
    else if (strcmp(monthName, "October") == 0) date->month = 10;
    else if (strcmp(monthName, "November") == 0) date->month = 11;
    else if (strcmp(monthName, "December") == 0) date->month = 12;
}

// Function to print the formatted date in a readable format
void printFormattedDate(const Date *date) {
    const char *monthNames[] = {
        "", "January", "February", "March", "April",
        "May", "June", "July", "August", "September",
        "October", "November", "December"
    };

    char formattedDate[DATE_FORMAT_LENGTH];
    snprintf(formattedDate, sizeof(formattedDate), "%02d %s %d", date->day, monthNames[date->month], date->year);
    printf("The formatted date is: %s\n", formattedDate);
}

// Function to check if a year is a leap year
int isLeapYear(int year) {
    if (year % 4 == 0) {
        if (year % 100 == 0) {
            if (year % 400 == 0) return 1; // Leap year
            return 0; // Not a leap year
        }
        return 1; // Leap year
    }
    return 0; // Not a leap year
}

// Function to get the number of days in a given month
int getDaysInMonth(int month, int year) {
    if (month == 2) {
        return isLeapYear(year) ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31; // For months with 31 days
}

// Function to validate if the parsed date is correct
int validateDate(const Date *date) {
    if (date->year < 1) return 0; // Invalid year
    if (date->month < 1 || date->month > 12) return 0; // Invalid month
    if (date->day < 1 || date->day > getDaysInMonth(date->month, date->year)) return 0; // Invalid day
    return 1; // Date is valid
}