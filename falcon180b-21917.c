//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TIME_JUMPS 10
#define MAX_TIME_JUMP_DISTANCE 100

struct Time {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
};

void print_time(struct Time time) {
    printf("%04d-%02d-%02d %02d:%02d:%02d\n", time.year, time.month, time.day, time.hour, time.minute, time.second);
}

int main() {
    srand(time(0));

    int num_jumps = rand() % MAX_TIME_JUMPS + 1;
    int max_distance = rand() % MAX_TIME_JUMP_DISTANCE + 1;

    struct Time start_time = {2022, 1, 1, 0, 0, 0};
    struct Time end_time = {3000, 1, 1, 0, 0, 0};

    printf("Welcome to the Cyberpunk Time Travel Simulator!\n");
    printf("You have %d time jumps available.\n", num_jumps);
    printf("The maximum distance you can travel per jump is %d years.\n", max_distance);

    int jumps_left = num_jumps;

    while (jumps_left > 0) {
        int distance;
        if (jumps_left == 1) {
            distance = max_distance;
        } else {
            distance = rand() % max_distance + 1;
        }

        int direction = rand() % 2;
        if (direction == 0) {
            start_time.year -= distance;
        } else {
            start_time.year += distance;
        }

        if (start_time.year < end_time.year) {
            jumps_left--;
            printf("Jump %d: ", jumps_left);
            print_time(start_time);
        } else {
            printf("You have reached the end of time travel.\n");
            break;
        }
    }

    return 0;
}