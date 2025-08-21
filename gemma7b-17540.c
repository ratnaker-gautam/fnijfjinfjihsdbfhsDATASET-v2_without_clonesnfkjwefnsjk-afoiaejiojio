//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main()
{
    // Define the GPS coordinates
    double lat = 40.712804;
    double lng = -74.006010;

    // Simulate GPS signal reception
    time_t t = time(NULL);
    int signal_strength = rand() % 100;
    if (signal_strength < 50)
    {
        printf("GPS signal weak.\n");
    }
    else
    {
        // Calculate the current time
        int hour = t / 3600;
        int minute = (t % 3600) / 60;
        int second = t % 60;

        // Display the current time and location
        printf("Time: %02d:%02d:%02d\n", hour, minute, second);
        printf("Lat: %.6f\n", lat);
        printf("Lng: %.6f\n", lng);

        // Simulate navigation instructions
        switch (rand() % 3)
        {
            case 0:
                printf("Drive north for 10 miles.\n");
                break;
            case 1:
                printf("Drive east for 10 miles.\n");
                break;
            case 2:
                printf("Drive south for 10 miles.\n");
                break;
            case 3:
                printf("Drive west for 10 miles.\n");
                break;
        }
    }

    return 0;
}