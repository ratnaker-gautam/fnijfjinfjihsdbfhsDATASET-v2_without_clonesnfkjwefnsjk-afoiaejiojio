//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int num1, num2, num3, num4, num5, num6, num7, num8, num9, num10;
    char sign, fortune[200];
    time_t t;

    t = time(NULL);
    srand(t);

    num1 = rand() % 11;
    num2 = rand() % 11;
    num3 = rand() % 11;
    num4 = rand() % 11;
    num5 = rand() % 11;
    num6 = rand() % 11;
    num7 = rand() % 11;
    num8 = rand() % 11;
    num9 = rand() % 11;
    num10 = rand() % 11;

    switch (num1)
    {
        case 0:
            sign = '+';
            break;
        case 1:
            sign = '-';
            break;
        case 2:
            sign = '*';
            break;
        case 3:
            sign = '&';
            break;
        case 4:
            sign = '$';
            break;
        case 5:
            sign = '%';
            break;
        case 6:
            sign = '^';
            break;
        case 7:
            sign = '&';
            break;
        case 8:
            sign = '#';
            break;
        case 9:
            sign = '@';
            break;
        case 10:
            sign = '#';
            break;
    }

    switch (num2)
    {
        case 0:
            sign = '+';
            break;
        case 1:
            sign = '-';
            break;
        case 2:
            sign = '*';
            break;
        case 3:
            sign = '&';
            break;
        case 4:
            sign = '$';
            break;
        case 5:
            sign = '%';
            break;
        case 6:
            sign = '^';
            break;
        case 7:
            sign = '&';
            break;
        case 8:
            sign = '#';
            break;
        case 9:
            sign = '@';
            break;
        case 10:
            sign = '#';
            break;
    }

    sprintf(fortune, "Your fortune is: You will %c%c %c and %c%c %c.", sign, num2, num3, sign, num4, num5);

    printf("%s", fortune);

    return 0;
}