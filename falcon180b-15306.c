//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVELS 100
#define MAX_TIME_DIFFERENCE 1000

struct time_travel {
    time_t time;
    int destination_time;
};

int main() {
    struct time_travel time_travels[MAX_TIME_TRAVELS];
    int num_time_travels = 0;

    srand(time(NULL));

    for (int i = 0; i < MAX_TIME_TRAVELS; i++) {
        time_travels[i].time = time(NULL);
        time_travels[i].destination_time = rand() % MAX_TIME_DIFFERENCE - MAX_TIME_DIFFERENCE / 2;
        num_time_travels++;
    }

    printf("You have %d time travels available.\n", num_time_travels);

    while (num_time_travels > 0) {
        printf("Enter the index of the time travel you want to take (0-%d): ", num_time_travels - 1);
        scanf("%d", &num_time_travels);

        if (num_time_travels >= 0 && num_time_travels < MAX_TIME_TRAVELS) {
            time_t current_time = time(NULL);
            time_t destination_time = time_travels[num_time_travels].destination_time + current_time;

            if (destination_time > current_time) {
                printf("Traveling to the future...\n");
                sleep(destination_time - current_time);
            } else {
                printf("Traveling to the past...\n");
                sleep(current_time - destination_time);
            }

            printf("You have arrived at your destination time: %s", ctime(&destination_time));
        } else {
            printf("Invalid time travel index.\n");
        }
    }

    return 0;
}