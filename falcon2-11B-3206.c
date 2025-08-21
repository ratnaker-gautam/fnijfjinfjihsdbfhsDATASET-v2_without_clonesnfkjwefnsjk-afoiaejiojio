//Falcon2-11B DATASET v1.0 Category: Stock market tracker ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 1000
#define MAX_BUFF_SIZE 10000

int main()
{
    char buff[MAX_BUFF_SIZE];
    char line[MAX_LINE_LENGTH];
    char symbol[5];
    char date[10];
    char time[10];
    char price[10];
    int i = 0;
    int j = 0;
    int len = 0;
    char* p = NULL;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL)
    {
        len = strlen(line);
        p = strtok(line, " ");
        while (p!= NULL)
        {
            switch (j)
            {
                case 0:
                    strcpy(symbol, p);
                    break;
                case 1:
                    strcpy(date, p);
                    break;
                case 2:
                    strcpy(time, p);
                    break;
                case 3:
                    strcpy(price, p);
                    break;
                default:
                    break;
            }
            j++;
            p = strtok(NULL, " ");
        }
        if (j == 4)
        {
            printf("%s %s %s %s\n", symbol, date, time, price);
            j = 0;
        }
    }
    return 0;
}