//Gemma-7B DATASET v1.0 Category: Time Travel Simulator ; Style: modular
#include <time.h>
#include <stdio.h>

#define MAX_TIME_TRAVEL 10

int main()
{
    int year, month, day, hour, minute, second;
    int time_travel_seconds;

    printf("Enter the year (YYYY): ");
    scanf("%d", &year);

    printf("Enter the month (MM): ");
    scanf("%d", &month);

    printf("Enter the day (DD): ");
    scanf("%d", &day);

    printf("Enter the hour (HH): ");
    scanf("%d", &hour);

    printf("Enter the minute (MM): ");
    scanf("%d", &minute);

    printf("Enter the second (SS): ");
    scanf("%d", &second);

    printf("Enter the time travel seconds (max: %d): ", MAX_TIME_TRAVEL);
    scanf("%d", &time_travel_seconds);

    time_travel_seconds = limit_time_travel(time_travel_seconds);

    printf("Your new time: ");
    print_time(year, month, day, hour, minute, second + time_travel_seconds);

    return 0;
}

int limit_time_travel(int seconds)
{
    if (seconds > MAX_TIME_TRAVEL)
    {
        return MAX_TIME_TRAVEL;
    }
    else
    {
        return seconds;
    }
}

void print_time(int year, int month, int day, int hour, int minute, int second)
{
    printf("%d-%02d-%02d %02d:%02d:%02d", year, month, day, hour, minute, second);
}