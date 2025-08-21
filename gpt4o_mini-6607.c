//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_LENGTH 100
#define MAX_DATE_LENGTH 30
#define FORMAT_STRING "%Y-%m-%d"

// Function to convert a natural date string to a structured time representation
struct tm parse_date(const char *date_str) {
    struct tm date_tm = {0};
    char format[] = "%B %d, %Y"; // e.g., "January 01, 2021"
    strptime(date_str, format, &date_tm);
    return date_tm;
}

// Function to print date in YYYY-MM-DD format
void print_iso_date(struct tm date_tm) {
    char buffer[MAX_DATE_LENGTH];
    strftime(buffer, sizeof(buffer), FORMAT_STRING, &date_tm);
    printf("Converted Date (ISO Format): %s\n", buffer);
}

// Function to convert month name to month number
int month_name_to_number(const char *month) {
    const char *months[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    for (int i = 0; i < 12; i++) {
        if (strcasecmp(months[i], month) == 0) {
            return i + 1;  // Month numbers are 1-12
        }
    }
    return -1;  // Error case: Month not found
}

// Function to check if a given year is a leap year
int is_leap_year(int year) {
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        return 1;  // Leap year
    }
    return 0;  // Not a leap year
}

// Function to validate the day for a given month and year
int validate_day(int year, int month, int day) {
    if (month < 1 || month > 12 || day < 1) {
        return 0; // Invalid month or day
    }

    int days_in_month[] = {31, 28 + is_leap_year(year), 31, 30, 31, 30, 
                            31, 31, 30, 31, 30, 31};

    if (day > days_in_month[month - 1]) {
        return 0; // Invalid day
    }

    return 1; // Valid day
}

// Main function to handle user input and conversion
int main() {
    char input[MAX_INPUT_LENGTH];
    printf("Enter a date (e.g., 'January 01, 2021'): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character

    struct tm date_tm = parse_date(input);

    // Validate the date
    if (!validate_day(date_tm.tm_year + 1900, date_tm.tm_mon + 1, date_tm.tm_mday)) {
        printf("Invalid date input!\n");
        return EXIT_FAILURE;
    }

    // Print the ISO format date
    print_iso_date(date_tm);

    return EXIT_SUCCESS;
}