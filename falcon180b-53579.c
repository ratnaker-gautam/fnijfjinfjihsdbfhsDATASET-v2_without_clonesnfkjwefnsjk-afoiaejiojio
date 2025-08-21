//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVEL 10
#define MAX_TIME_STREAM_LENGTH 1000

typedef struct {
    int time_travel_index;
    int time_stream[MAX_TIME_STREAM_LENGTH];
} TimeTraveler;

void init_time_stream(TimeTraveler *traveler) {
    for (int i = 0; i < MAX_TIME_STREAM_LENGTH; i++) {
        traveler->time_stream[i] = 0;
    }
    traveler->time_travel_index = 0;
}

void add_time_stream(TimeTraveler *traveler, int time) {
    if (traveler->time_travel_index >= MAX_TIME_STREAM_LENGTH) {
        printf("Time stream full!\n");
        return;
    }
    traveler->time_stream[traveler->time_travel_index++] = time;
}

void print_time_stream(TimeTraveler *traveler) {
    printf("Time stream:\n");
    for (int i = 0; i < traveler->time_travel_index; i++) {
        printf("%d ", traveler->time_stream[i]);
    }
    printf("\n");
}

int main() {
    TimeTraveler time_traveler;
    init_time_stream(&time_traveler);

    int choice, time;
    while (1) {
        printf("1. Add time\n2. Print time stream\n3. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter time:\n");
            scanf("%d", &time);
            add_time_stream(&time_traveler, time);
        } else if (choice == 2) {
            print_time_stream(&time_traveler);
        } else if (choice == 3) {
            break;
        }
    }

    return 0;
}