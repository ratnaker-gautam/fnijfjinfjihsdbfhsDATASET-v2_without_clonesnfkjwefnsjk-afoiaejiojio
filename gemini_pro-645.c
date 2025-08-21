//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    int yr, day, month, ch, flag=0;
    long double seconds;

    struct tm dateTime, result; // using 'struct' to represent time
    char *days[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};    

    time_t now = time(NULL);
    struct tm *currentTime = localtime(&now);

    dateTime.tm_year = currentTime->tm_year; //current year
    dateTime.tm_mon = currentTime->tm_mon;   //current month
    dateTime.tm_mday = currentTime->tm_mday; //current day

    printf("\n\t\t **Time Travel Simulator**");
    printf("\n\t---------------------------------");
    printf("\n\n1. Go to Past\n2. Come to Future\nEnter your choice(1/2): ");
    scanf("%d", &ch);

    switch(ch)
    {
        case 1:
            printf("\nEnter the Year to Go to Past: ");
            scanf("%d", &yr);

            if(yr<1970)
            {
                printf("Sorry! Can't go to that era... beyond the scope.");
                exit(0);
            }
            else
            {
                dateTime.tm_year = yr - 1900;
                flag=1;
            }
            break;

        case 2:
            printf("\nEnter the Year to Come to Future: ");
            scanf("%d", &yr);

            if(yr>2038)
            {
                printf("Sorry! Can't go that far... beyond the scope.");
                exit(0);
            }
            else
            {
                dateTime.tm_year = yr - 1900;
                flag=1;
            }
            break;

        default:
            printf("Invalid Choice! Try again...");
    }

    if(flag==1)
    {
        printf("\nEnter the Month(1-12): ");
        scanf("%d", &month);
        
        dateTime.tm_mon = month-1;

        printf("\nEnter the Day(1-31): ");
        scanf("%d", &day);
        
        dateTime.tm_mday = day;

        seconds = mktime(&dateTime); // converting time to seconds
        result = *localtime(&seconds); // converting seconds to time

        printf("\n\nYou are now in: %s", days[result.tm_wday]);
        printf("\nDate: %d/%d/%d", result.tm_mday, result.tm_mon+1, result.tm_year+1900);
        printf("\nTime: %d:%d:%d", result.tm_hour, result.tm_min, result.tm_sec);
    }
    
    printf("\nEnjoy Your Time Journey!!\n");
    
    return 0;
}