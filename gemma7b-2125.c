//Gemma-7B DATASET v1.0 Category: Time Travel Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int year, month, day, hour, minute, second;
    printf("Enter the year: ");
    scanf("%d", &year);
    printf("Enter the month: ");
    scanf("%d", &month);
    printf("Enter the day: ");
    scanf("%d", &day);
    printf("Enter the hour: ");
    scanf("%d", &hour);
    printf("Enter the minute: ");
    scanf("%d", &minute);
    printf("Enter the second: ");
    scanf("%d", &second);

    int timestamp = year * 10000000 + month * 100000 + day * 10000 + hour * 1000 + minute * 60 + second;

    char message[200];
    printf("Enter your message: ");
    scanf("%s", message);

    time_travel(timestamp, message);

    return 0;
}

void time_travel(int timestamp, char *message)
{
    int year, month, day, hour, minute, second;
    year = timestamp / 10000000;
    month = (timestamp / 100000) % 12;
    day = (timestamp / 10000) % 31;
    hour = (timestamp / 1000) % 24;
    minute = (timestamp / 60) % 60;
    second = timestamp % 60;

    printf("Time Travel Report:\n");
    printf("Year: %d\n", year);
    printf("Month: %d\n", month);
    printf("Day: %d\n", day);
    printf("Hour: %d\n", hour);
    printf("Minute: %d\n", minute);
    printf("Second: %d\n", second);

    printf("Message: %s\n", message);

    printf("----------------------------------------\n");
}