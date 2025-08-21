//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store date and time information
typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} DateTime;

// Function to convert a string to a DateTime structure
DateTime string_to_datetime(char *string) {
    DateTime dt;
    sscanf(string, "%d-%d-%d %d:%d:%d", &dt.year, &dt.month, &dt.day, &dt.hour, &dt.minute, &dt.second);
    return dt;
}

// Function to convert a DateTime structure to a string
char *datetime_to_string(DateTime dt) {
    char *string = malloc(20);
    sprintf(string, "%d-%d-%d %d:%d:%d", dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second);
    return string;
}

// Function to add days to a DateTime structure
DateTime add_days(DateTime dt, int days) {
    dt.day += days;
    while (dt.day > 30) {
        dt.day -= 30;
        dt.month++;
    }
    while (dt.month > 12) {
        dt.month -= 12;
        dt.year++;
    }
    return dt;
}

// Function to subtract days from a DateTime structure
DateTime subtract_days(DateTime dt, int days) {
    dt.day -= days;
    while (dt.day < 1) {
        dt.day += 30;
        dt.month--;
    }
    while (dt.month < 1) {
        dt.month += 12;
        dt.year--;
    }
    return dt;
}

// Function to compare two DateTime structures
int compare_datetimes(DateTime dt1, DateTime dt2) {
    if (dt1.year != dt2.year) {
        return dt1.year - dt2.year;
    }
    if (dt1.month != dt2.month) {
        return dt1.month - dt2.month;
    }
    if (dt1.day != dt2.day) {
        return dt1.day - dt2.day;
    }
    if (dt1.hour != dt2.hour) {
        return dt1.hour - dt2.hour;
    }
    if (dt1.minute != dt2.minute) {
        return dt1.minute - dt2.minute;
    }
    if (dt1.second != dt2.second) {
        return dt1.second - dt2.second;
    }
    return 0;
}

// Function to print the menu
void print_menu() {
    printf("1. Convert a string to a DateTime structure\n");
    printf("2. Convert a DateTime structure to a string\n");
    printf("3. Add days to a DateTime structure\n");
    printf("4. Subtract days from a DateTime structure\n");
    printf("5. Compare two DateTime structures\n");
    printf("6. Quit\n");
}

// Main function
int main() {
    // Initialize the date and time
    DateTime dt = {2023, 3, 8, 15, 30, 0};

    // Loop until the user quits
    while (1) {
        // Print the menu
        print_menu();

        // Get the user's choice
        int choice;
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                // Convert a string to a DateTime structure
                char string[20];
                printf("Enter a string: ");
                scanf("%s", string);
                dt = string_to_datetime(string);
                printf("The DateTime structure is: %s\n", datetime_to_string(dt));
                break;
            case 2:
                // Convert a DateTime structure to a string
                printf("The DateTime structure is: %s\n", datetime_to_string(dt));
                break;
            case 3:
                // Add days to a DateTime structure
                int days;
                printf("Enter the number of days to add: ");
                scanf("%d", &days);
                dt = add_days(dt, days);
                printf("The new DateTime structure is: %s\n", datetime_to_string(dt));
                break;
            case 4:
                // Subtract days from a DateTime structure
                printf("Enter the number of days to subtract: ");
                scanf("%d", &days);
                dt = subtract_days(dt, days);
                printf("The new DateTime structure is: %s\n", datetime_to_string(dt));
                break;
            case 5:
                // Compare two DateTime structures
                char string2[20];
                printf("Enter the second string: ");
                scanf("%s", string2);
                DateTime dt2 = string_to_datetime(string2);
                int comparison = compare_datetimes(dt, dt2);
                if (comparison == 0) {
                    printf("The two DateTime structures are equal.\n");
                } else if (comparison > 0) {
                    printf("The first DateTime structure is greater than the second.\n");
                } else {
                    printf("The first DateTime structure is less than the second.\n");
                }
                break;
            case 6:
                // Quit
                return 0;
        }
    }

    return 0;
}