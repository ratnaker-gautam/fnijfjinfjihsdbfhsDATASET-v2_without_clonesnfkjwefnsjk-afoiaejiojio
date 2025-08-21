//Gemma-7B DATASET v1.0 Category: Time Travel Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    time_t t = time(NULL);
    srand(t);

    int n = rand() % 10;
    int year = 1900 + n;

    printf("Year: %d\n", year);

    // Surveillance
    FILE *fp = fopen("surveillance.txt", "a");
    fprintf(fp, "Date: %s, Time: %s, Subject: %d\n", asctime(localtime(&t)), asctime(localtime(&t)), year);
    fclose(fp);

    // Random Event
    int event = rand() % 10;
    switch (event)
    {
        case 0:
            printf("You are robbed.\n");
            break;
        case 1:
            printf("You get sick.\n");
            break;
        case 2:
            printf("You witness a murder.\n");
            break;
        default:
            printf("Nothing happens.\n");
            break;
    }

    // Time Travel
    if (rand() % 2 == 0)
    {
        year = 1900 + n + 10;
        printf("You travel forward in time to %d.\n", year);
    }

    // Final Surveillance
    fp = fopen("surveillance.txt", "a");
    fprintf(fp, "Date: %s, Time: %s, Subject: %d\n", asctime(localtime(&t)), asctime(localtime(&t)), year);
    fclose(fp);

    return;
}