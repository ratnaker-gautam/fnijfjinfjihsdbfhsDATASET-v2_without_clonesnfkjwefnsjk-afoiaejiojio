//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <time.h>

#define MAX_LINE 1024
#define MAX_TIME 100

typedef struct {
    int year, month, day;
    char description[MAX_LINE];
} Event;

Event events[MAX_TIME];
int current_time = 0;

void init_events() {
    events[current_time].year = 2022;
    events[current_time].month = 9;
    events[current_time].day = 23;
    strcpy(events[current_time].description, "You are born.");
}

void print_event() {
    printf("%02d/%02d/%d: %s\n", events[current_time].month, events[current_time].day, events[current_time].year, events[current_time].description);
}

void travel(int num) {
    current_time += num;
    if (current_time < 0 || current_time >= MAX_TIME) {
        printf("Invalid time travel.\n");
        return;
    }
    print_event();
}

int main() {
    init_events();
    print_event();

    char input[10];
    int num;

    while (1) {
        printf("Enter 't' to travel in time or 'q' to quit: ");
        fgets(input, sizeof(input), stdin);
        input[strlen(input) - 1] = '\0';

        if (strcmp(input, "t") == 0) {
            printf("Enter number of years/months/days: ");
            fgets(input, sizeof(input), stdin);
            sscanf(input, "%d", &num);
            travel(num);
        } else if (strcmp(input, "q") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}