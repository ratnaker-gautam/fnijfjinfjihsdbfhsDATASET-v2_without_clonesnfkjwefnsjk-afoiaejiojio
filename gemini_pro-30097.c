//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Declare the data structures that we will be using
typedef struct {
    int year;
    int month;
    int day;
} Date;

// Declare the functions that we will be using
void printDate(Date date);
Date createDate(int year, int month, int day);
Date addDaysToDate(Date date, int days);
Date subtractDaysFromDate(Date date, int days);
int compareDates(Date date1, Date date2);

// Define the main function
int main() {
    // Create a date object
    Date date = createDate(2020, 3, 8);

    // Print the date
    printDate(date);

    // Add 10 days to the date
    date = addDaysToDate(date, 10);

    // Print the date again
    printDate(date);

    // Subtract 5 days from the date
    date = subtractDaysFromDate(date, 5);

    // Print the date again
    printDate(date);

    // Compare the date to another date
    Date otherDate = createDate(2020, 3, 13);
    int comparisonResult = compareDates(date, otherDate);

    // Print the comparison result
    if (comparisonResult == 0) {
        printf("The two dates are equal.\n");
    } else if (comparisonResult < 0) {
        printf("The first date is earlier than the second date.\n");
    } else {
        printf("The first date is later than the second date.\n");
    }

    return 0;
}

// Define the function to print a date
void printDate(Date date) {
    printf("%d-%d-%d\n", date.year, date.month, date.day);
}

// Define the function to create a date
Date createDate(int year, int month, int day) {
    Date date;
    date.year = year;
    date.month = month;
    date.day = day;
    return date;
}

// Define the function to add days to a date
Date addDaysToDate(Date date, int days) {
    date.day += days;
    while (date.day > 31) {
        date.day -= 31;
        date.month++;
    }
    while (date.month > 12) {
        date.month -= 12;
        date.year++;
    }
    return date;
}

// Define the function to subtract days from a date
Date subtractDaysFromDate(Date date, int days) {
    date.day -= days;
    while (date.day < 1) {
        date.day += 31;
        date.month--;
    }
    while (date.month < 1) {
        date.month += 12;
        date.year--;
    }
    return date;
}

// Define the function to compare two dates
int compareDates(Date date1, Date date2) {
    if (date1.year != date2.year) {
        return date1.year - date2.year;
    } else if (date1.month != date2.month) {
        return date1.month - date2.month;
    } else {
        return date1.day - date2.day;
    }
}