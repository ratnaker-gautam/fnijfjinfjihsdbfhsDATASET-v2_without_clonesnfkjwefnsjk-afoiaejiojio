//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

int main()
{
    int state = 0; // 0 -> red, 1 -> green, 2 -> yellow
    int time;

    while (1)
    {
        switch (state)
        {
        case 0:
            printf("%sRed light is on.\n%s", RED, RESET);
            time = 5;
            while (time--)
            {
                sleep(1);
                printf("%sTime remaining: %d\n%s", RED, time, RESET);
            }
            state = 1;
            break;
        case 1:
            printf("%sGreen light is on.\n%s", GREEN, RESET);
            time = 10;
            while (time--)
            {
                sleep(1);
                printf("%sTime remaining: %d\n%s", GREEN, time, RESET);
            }
            state = 2;
            break;
        case 2:
            printf("%sYellow light is on.\n%s", YELLOW, RESET);
            time = 2;
            while (time--)
            {
                sleep(1);
                printf("%sTime remaining: %d\n%s", YELLOW, time, RESET);
            }
            state = 0;
            break;
        }
    }

    return 0;
}