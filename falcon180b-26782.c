//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DATE_LENGTH 100

typedef struct {
    int year;
    int month;
    int day;
    char date_str[MAX_DATE_LENGTH];
} Date;

void parse_date_string(const char* date_str, Date* date) {
    char* endptr;

    // Extract year
    strptime(date_str, "%Y-%m-%d", &date->year);

    // Extract month and day
    strptime(date_str, "%m/%d/%Y", &date->month);
    strptime(date_str, "%d/%m/%Y", &date->day);

    // Set date string
    strcpy(date->date_str, date_str);
}

void print_date(const Date* date) {
    printf("Year: %d\n", date->year);
    printf("Month: %d\n", date->month);
    printf("Day: %d\n", date->day);
    printf("Date: %s\n", date->date_str);
}

int main() {
    Date date;
    char input_date[MAX_DATE_LENGTH];
    char* token;

    // Prompt user for input
    printf("Enter a date in the format YYYY-MM-DD, MM/DD/YYYY or DD/MM/YYYY: ");
    fgets(input_date, MAX_DATE_LENGTH, stdin);

    // Remove newline character
    input_date[strcspn(input_date, "\n")] = '\0';

    // Parse input date
    parse_date_string(input_date, &date);

    // Check for invalid input
    if (date.year == 0 || date.month == 0 || date.day == 0) {
        printf("Invalid date format.\n");
        return 1;
    }

    // Print date in different formats
    printf("Date entered in format: %s\n", input_date);
    printf("Date in format YYYY-MM-DD: %s\n", date.date_str);
    printf("Date in format MM/DD/YYYY: %04d-%02d-%02d\n", date.year, date.month, date.day);
    printf("Date in format DD/MM/YYYY: %02d/%02d/%04d\n", date.day, date.month, date.year);

    return 0;
}