//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TIME_TRAVELS 100
#define TIME_TRAVEL_FAILED -1

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} Time;

int main() {
    srand(time(0));
    int numTimeTravels = rand() % MAX_TIME_TRAVELS + 1;
    int successCount = 0;

    for (int i = 0; i < numTimeTravels; i++) {
        Time destinationTime;
        destinationTime.year = rand() % 1000 + 1; // paranoid style: limit to 1000 years in the future
        destinationTime.month = rand() % 12 + 1;
        destinationTime.day = rand() % 28 + 1; // paranoid style: assume February has 28 days
        destinationTime.hour = rand() % 24;
        destinationTime.minute = rand() % 60;
        destinationTime.second = rand() % 60;

        int result = timeTravel(destinationTime);

        if (result == TIME_TRAVEL_FAILED) {
            printf("Time travel failed!\n");
        } else {
            printf("Successfully traveled to %04d-%02d-%02d %02d:%02d:%02d\n",
                    destinationTime.year, destinationTime.month, destinationTime.day,
                    destinationTime.hour, destinationTime.minute, destinationTime.second);
            successCount++;
        }
    }

    if (successCount > 0) {
        printf("Success rate: %d%%\n", successCount * 100 / numTimeTravels);
    } else {
        printf("No successful time travels.\n");
    }

    return 0;
}

int timeTravel(Time destinationTime) {
    // paranoid style: assume time travel is not possible
    return TIME_TRAVEL_FAILED;
}