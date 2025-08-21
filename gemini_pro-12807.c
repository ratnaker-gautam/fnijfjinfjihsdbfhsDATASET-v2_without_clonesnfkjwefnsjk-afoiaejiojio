//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// Function to convert a Gregorian date to a Julian date
int gregorian_to_julian(int day, int month, int year)
{
    int julian_date;

    // Calculate the Julian date
    julian_date = (1461 * (year + 4800 + (month - 14) / 12)) / 4 + (367 * (month - 2 - 12 * ((month - 14) / 12))) / 12 - (3 * ((year + 4900 + (month - 14) / 12) / 100)) / 4 + day - 32075;

    // Return the Julian date
    return julian_date;
}

// Function to convert a Julian date to a Gregorian date
void julian_to_gregorian(int julian_date, int *day, int *month, int *year)
{
    int a, b, c, d, e, f;

    // Calculate the Gregorian date
    a = julian_date + 32075;
    b = (4 * a + 3) / 1461;
    c = a - (1461 * b) / 4;
    d = (4 * c + 3) / 367;
    e = c - (367 * d) / 4;
    f = d + 12 * e + 3;
    *month = (f - 3) / 10 - 1;
    *year = b - 4800 + *month / 12;
    *day = f - (10 * *month + 3);
}

// Function to print the Gregorian date
void print_gregorian_date(int day, int month, int year)
{
    // Print the Gregorian date
    printf("The Gregorian date is: %d/%d/%d\n", day, month + 1, year);
}

// Function to print the Julian date
void print_julian_date(int julian_date)
{
    // Print the Julian date
    printf("The Julian date is: %d\n", julian_date);
}

// Main function
int main()
{
    int day, month, year, julian_date;

    // Get the Gregorian date from the user
    printf("Enter the Gregorian date (day/month/year): ");
    scanf("%d/%d/%d", &day, &month, &year);

    // Convert the Gregorian date to a Julian date
    julian_date = gregorian_to_julian(day, month, year);

    // Print the Julian date
    print_julian_date(julian_date);

    // Convert the Julian date to a Gregorian date
    julian_to_gregorian(julian_date, &day, &month, &year);

    // Print the Gregorian date
    print_gregorian_date(day, month, year);

    return 0;
}