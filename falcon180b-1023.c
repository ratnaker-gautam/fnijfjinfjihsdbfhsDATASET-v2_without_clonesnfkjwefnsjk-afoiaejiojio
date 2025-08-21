//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LEN 100

int main()
{
    char input_date[MAX_LEN];
    char output_date[MAX_LEN];
    char *token;
    struct tm date;
    int year, month, day;
    int len;
    int i;
    int found = 0;

    printf("Enter a date in the format 'dd/mm/yyyy': ");
    fgets(input_date, MAX_LEN, stdin);
    len = strlen(input_date);
    strtok(input_date, " ");
    token = strtok(NULL, " ");
    while (token!= NULL)
    {
        if (strlen(token)!= 2)
        {
            printf("Invalid date format!\n");
            exit(1);
        }
        if (found == 0)
        {
            if (strlen(token) == 2 && token[0] == '0')
            {
                month = atoi(token) - 1;
            }
            else
            {
                month = atoi(token);
            }
            found = 1;
        }
        else if (found == 1)
        {
            day = atoi(token);
        }
        else if (found == 2)
        {
            year = atoi(token);
            break;
        }
        token = strtok(NULL, " ");
    }
    if (found!= 3)
    {
        printf("Invalid date format!\n");
        exit(1);
    }
    date.tm_sec = 0;
    date.tm_min = 0;
    date.tm_hour = 0;
    date.tm_mday = day;
    date.tm_mon = month;
    date.tm_year = year - 1900;
    date.tm_wday = 0;
    date.tm_yday = 0;
    strftime(output_date, MAX_LEN, "%A, %B %d, %Y", &date);
    printf("The date '%s' is '%s'.\n", input_date, output_date);
    return 0;
}