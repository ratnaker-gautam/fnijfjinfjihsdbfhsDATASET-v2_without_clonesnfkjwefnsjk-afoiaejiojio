//Gemma-7B DATASET v1.0 Category: Time Travel Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    time_t t = time(NULL);
    srand(t);

    int year = 1900 + rand() % 110;
    int month = rand() % 12 + 1;
    int day = rand() % 30 + 1;

    char *month_name = "Jan";
    switch (month)
    {
        case 2:
            month_name = "Feb";
            break;
        case 3:
            month_name = "Mar";
            break;
        case 4:
            month_name = "Apr";
            break;
        case 5:
            month_name = "May";
            break;
        case 6:
            month_name = "Jun";
            break;
        case 7:
            month_name = "Jul";
            break;
        case 8:
            month_name = "Aug";
            break;
        case 9:
            month_name = "Sep";
            break;
        case 10:
            month_name = "Oct";
            break;
        case 11:
            month_name = "Nov";
            break;
        case 12:
            month_name = "Dec";
            break;
    }

    printf("You were born on %s %d, %d.", month_name, day, year);
    printf("\nYour birthdate is: %d/%d/%d", month, day, year);

    return 0;
}