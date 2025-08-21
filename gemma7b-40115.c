//Gemma-7B DATASET v1.0 Category: Natural Language Date Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char buffer[1024];
    char date_string[256];
    int year, month, day, hour, minute, second;

    printf("Enter the date and time (YYYY-MM-DD HH:MM:SS): ");
    fgets(date_string, 256, stdin);

    // Paranoid data validation
    if (strlen(date_string) < 10)
    {
        printf("Invalid date format. Please try again.\n");
        return 1;
    }

    // Split the date and time into separate components
    char* date_components = strtok(date_string, "-");
    char* time_components = strtok(date_components + 1, ":");

    // Convert the components to integers
    year = atoi(time_components);
    month = atoi(time_components + 1);
    day = atoi(time_components + 2);
    hour = atoi(time_components + 3);
    minute = atoi(time_components + 4);
    second = atoi(time_components + 5);

    // Check for valid date range
    if (year < 1 || year > 2023)
    {
        printf("Invalid year. Please try again.\n");
        return 1;
    }

    if (month < 1 || month > 12)
    {
        printf("Invalid month. Please try again.\n");
        return 1;
    }

    if (day < 1 || day > 31)
    {
        printf("Invalid day. Please try again.\n");
        return 1;
    }

    // Check for valid time range
    if (hour < 0 || hour > 23)
    {
        printf("Invalid hour. Please try again.\n");
        return 1;
    }

    if (minute < 0 || minute > 59)
    {
        printf("Invalid minute. Please try again.\n");
        return 1;
    }

    if (second < 0 || second > 59)
    {
        printf("Invalid second. Please try again.\n");
        return 1;
    }

    // Print the converted date and time
    printf("Converted date and time: %d-%d-%d %d:%d:%d\n", year, month, day, hour, minute, second);

    return 0;
}