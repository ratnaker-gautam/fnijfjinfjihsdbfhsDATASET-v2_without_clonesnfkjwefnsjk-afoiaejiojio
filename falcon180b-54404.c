//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_TRAVEL_DISTANCE 1000
#define MAX_TIME_TRAVEL_DURATION 1000
#define TIME_TRAVEL_SPEED 1

struct time_travel_data {
    int distance;
    int duration;
    time_t start_time;
    time_t end_time;
};

void print_time_travel_data(struct time_travel_data *data) {
    printf("Distance: %d\n", data->distance);
    printf("Duration: %d\n", data->duration);
    printf("Start Time: %s\n", ctime(&data->start_time));
    printf("End Time: %s\n", ctime(&data->end_time));
}

int main() {
    int distance, duration;

    printf("Enter the distance to time travel (in seconds): ");
    scanf("%d", &distance);

    printf("Enter the duration of time travel (in seconds): ");
    scanf("%d", &duration);

    if (distance <= 0 || duration <= 0) {
        printf("Invalid input. Distance and duration must be greater than zero.\n");
        return 1;
    }

    if (distance > MAX_TIME_TRAVEL_DISTANCE || duration > MAX_TIME_TRAVEL_DURATION) {
        printf("Invalid input. Distance and duration must be less than or equal to %d and %d respectively.\n", MAX_TIME_TRAVEL_DISTANCE, MAX_TIME_TRAVEL_DURATION);
        return 1;
    }

    time_t start_time = time(NULL);
    time_t end_time = start_time + duration;

    struct time_travel_data data = {
       .distance = distance,
       .duration = duration,
       .start_time = start_time,
       .end_time = end_time
    };

    printf("Starting time travel...\n");
    for (int i = 0; i < duration; i++) {
        printf("Time traveled: %d seconds\n", i);
        time_travel(&data);
    }

    printf("Time travel complete.\n");
    print_time_travel_data(&data);

    return 0;
}

void time_travel(struct time_travel_data *data) {
    time_t current_time = time(NULL);
    if (current_time >= data->end_time) {
        printf("Time travel complete.\n");
        return;
    }

    int distance_traveled = current_time - data->start_time;
    if (distance_traveled >= data->distance) {
        printf("Time travel complete.\n");
        return;
    }

    time_t new_time = current_time + TIME_TRAVEL_SPEED;
    if (new_time > data->end_time) {
        new_time = data->end_time;
    }

    time_t time_diff = new_time - current_time;
    sleep(time_diff);
}