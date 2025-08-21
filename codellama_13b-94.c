//Code Llama-13B DATASET v1.0 Category: Natural Language Date Converter ; Style: recursive
// DateConverter.c
#include <stdio.h>

int main() {
    // Declare variables
    int day, month, year;

    // Prompt user for input
    printf("Enter a date (dd/mm/yyyy): ");
    scanf("%d/%d/%d", &day, &month, &year);

    // Recursively call function to convert date
    convertDate(day, month, year);

    return 0;
}

void convertDate(int day, int month, int year) {
    // Base case: If year is a leap year and month is February, return day as 29
    if (isLeapYear(year) && month == 2) {
        printf("%d\n", day);
        return;
    }

    // Recursive case: If year is a leap year and month is not February, return day as 28
    if (isLeapYear(year) && month != 2) {
        printf("%d\n", day);
        return;
    }

    // Recursive case: If year is not a leap year, return day as 28
    if (!isLeapYear(year)) {
        printf("%d\n", day);
        return;
    }
}

// Function to check if year is a leap year
int isLeapYear(int year) {
    // Check if year is divisible by 4
    if (year % 4 == 0) {
        return 1;
    }

    // Check if year is divisible by 100
    if (year % 100 == 0) {
        return 0;
    }

    // Check if year is divisible by 400
    if (year % 400 == 0) {
        return 1;
    }

    return 0;
}