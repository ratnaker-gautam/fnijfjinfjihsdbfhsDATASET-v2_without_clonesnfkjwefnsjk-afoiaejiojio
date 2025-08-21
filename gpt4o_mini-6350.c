//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define BUFFER_SIZE 256

typedef struct {
    char description[BUFFER_SIZE];
    struct tm timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} TimeMachine;

void initializeTimeMachine(TimeMachine *tm) {
    tm->count = 0;
}

void addEvent(TimeMachine *tm, const char *description, struct tm timestamp) {
    if (tm->count < MAX_EVENTS) {
        strncpy(tm->events[tm->count].description, description, BUFFER_SIZE);
        tm->events[tm->count].timestamp = timestamp;
        tm->count++;
    } else {
        printf("Event log is full! Cannot add more events.\n");
    }
}

void displayEvents(const TimeMachine *tm) {
    printf("---- Time Machine Event Log ----\n");
    for (int i = 0; i < tm->count; i++) {
        char buffer[BUFFER_SIZE];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tm->events[i].timestamp);
        printf("[%d] %s - %s\n", i + 1, buffer, tm->events[i].description);
    }
    printf("----------------------------------\n");
}

void timeTravel(TimeMachine *tm, int index) {
    if (index < 0 || index >= tm->count) {
        printf("Invalid event index for time travel.\n");
        return;
    }

    struct tm travel_time = tm->events[index].timestamp;
    printf("Traveling to: [%d] %s - %s\n", index + 1, asctime(&travel_time), 
           tm->events[index].description);
    
    time_t raw_time = mktime(&travel_time);
    if (raw_time == -1) {
        printf("Error converting time.\n");
        return;
    }

    // Simulate time requirements (e.g., fixing the time machine)
    printf("Fixing the time machine...\n");
    sleep(2);
    printf("Time machine is fixed. Traveling through time...\n");
    sleep(2);
    
    // "Arriving" in the specified time
    printf("Arrived at the specified time: %s", asctime(&travel_time));
}

int main() {
    TimeMachine tm;
    initializeTimeMachine(&tm);

    // Setting up some sample events
    struct tm event_time1 = {0};
    strptime("2023-10-01 08:30", "%Y-%m-%d %H:%M", &event_time1);
    addEvent(&tm, "Visited the future.", event_time1);

    struct tm event_time2 = {0};
    strptime("1000-01-01 15:00", "%Y-%m-%d %H:%M", &event_time2);
    addEvent(&tm, "Spoke with a Viking.", event_time2);

    struct tm event_time3 = {0};
    strptime("1776-07-04 12:00", "%Y-%m-%d %H:%M", &event_time3);
    addEvent(&tm, "Witnessed the Declaration of Independence.", event_time3);

    struct tm event_time4 = {0};
    strptime("1969-07-20 02:56", "%Y-%m-%d %H:%M", &event_time4);
    addEvent(&tm, "Observed the Moon landing.", event_time4);

    struct tm event_time5 = {0};
    strptime("2020-12-31 23:59", "%Y-%m-%d %H:%M", &event_time5);
    addEvent(&tm, "Celebrated New Year's Eve.", event_time5);
    
    displayEvents(&tm);

    int choice;
    while (1) {
        printf("Enter the event number to time travel to (-1 to exit): ");
        scanf("%d", &choice);
        
        if (choice == -1) {
            break;
        }
        timeTravel(&tm, choice - 1);
    }

    printf("Exiting the Time Travel Simulator.\n");
    return 0;
}