//Falcon2-11B DATASET v1.0 Category: Time Travel Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_TIME_SLOT 1000

struct time_slot {
    int time;
    int destination_time;
};

int main() {
    srand(time(NULL));
    struct time_slot time_slots[MAX_TIME_SLOT];

    for(int i = 0; i < MAX_TIME_SLOT; i++) {
        time_slots[i].time = rand() % (MAX_TIME_SLOT + 1);
        time_slots[i].destination_time = time_slots[i].time + rand() % (MAX_TIME_SLOT + 1);
    }

    printf("Time Travel Simulator\n");
    printf(" * Press 1 to see current time\n");
    printf(" * Press 2 to go to a random time in the past\n");
    printf(" * Press 3 to go to a random time in the future\n");
    printf(" * Press 4 to exit\n");

    int choice;
    do {
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);

        if(choice == 1) {
            struct time_slot current_time = time_slots[rand() % MAX_TIME_SLOT];
            printf("Current time: %d\n", current_time.time);
            printf("Destination time: %d\n", current_time.destination_time);
        } else if(choice == 2) {
            struct time_slot past_time = time_slots[rand() % MAX_TIME_SLOT];
            printf("Past time: %d\n", past_time.time);
            printf("Destination time: %d\n", past_time.destination_time);
        } else if(choice == 3) {
            struct time_slot future_time = time_slots[rand() % MAX_TIME_SLOT];
            printf("Future time: %d\n", future_time.time);
            printf("Destination time: %d\n", future_time.destination_time);
        } else if(choice == 4) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid choice.\n");
        }
    } while(choice!= 4);

    return 0;
}