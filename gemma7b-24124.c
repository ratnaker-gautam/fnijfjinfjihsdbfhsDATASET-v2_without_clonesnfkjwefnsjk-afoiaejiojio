//Gemma-7B DATASET v1.0 Category: Time Travel Simulator ; Style: shocked
#include <stdio.h>
#include <time.h>

int main()
{
    time_t t = time(NULL);
    srand(t);

    int year = 1900 + rand() % 100;
    int month = rand() % 12 + 1;
    int day = rand() % 30 + 1;

    printf("You have traveled back in time to: %d-%d-%d\n", year, month, day);

    switch (month)
    {
        case 1:
            printf("It is January. The streets are icy.\n");
            break;
        case 2:
            printf("It is February. The weather is mild.\n");
            break;
        case 3:
            printf("It is March. The flowers are blooming.\n");
            break;
        case 4:
            printf("It is April. The weather is warm.\n");
            break;
        case 5:
            printf("It is May. The flowers are in bloom.\n");
            break;
        case 6:
            printf("It is June. The weather is hot.\n");
            break;
        case 7:
            printf("It is July. The weather is scorching hot.\n");
            break;
        case 8:
            printf("It is August. The weather is warm.\n");
            break;
        case 9:
            printf("It is September. The weather is mild.\n");
            break;
        case 10:
            printf("It is October. The leaves are changing colors.\n");
            break;
        case 11:
            printf("It is November. The weather is cool.\n");
            break;
        case 12:
            printf("It is December. The weather is cold.\n");
            break;
    }

    return 0;
}