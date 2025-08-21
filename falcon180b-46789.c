//Falcon-180B DATASET v1.0 Category: Appointment Scheduler ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_NAME_LEN 50
#define MAX_EVENT_DESC_LEN 200

typedef struct {
    char name[MAX_EVENT_NAME_LEN];
    char description[MAX_EVENT_DESC_LEN];
    time_t start_time;
    time_t end_time;
} Event;

void surrealist_event_scheduler() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    srand(time(NULL)); // Seed the random number generator with the current time

    while (num_events < MAX_EVENTS) {
        Event new_event;
        strcpy(new_event.name, "Surreal ");
        strcat(new_event.name, rand() % 2? "Dream" : "Nightmare");
        strcpy(new_event.description, "A ");
        strcat(new_event.description, rand() % 2? "beautiful" : "terrifying");
        strcat(new_event.description, " journey through the subconscious mind.");
        new_event.start_time = time(NULL) + rand() % 86400; // Random start time within the next 24 hours
        new_event.end_time = new_event.start_time + rand() % 3600; // Random duration between 1 and 6 hours

        int i;
        for (i = 0; i < num_events; i++) {
            if (events[i].start_time > new_event.start_time ||
                (events[i].start_time == new_event.start_time && events[i].end_time > new_event.end_time)) {
                break;
            }
        }

        if (i == num_events) {
            num_events++;
            events[num_events - 1] = new_event;
        }
    }

    printf("Surrealist Event Schedule:\n");
    printf("---------------------------\n");

    for (int i = 0; i < num_events; i++) {
        struct tm start_time_struct, end_time_struct;
        localtime_r(&events[i].start_time, &start_time_struct);
        localtime_r(&events[i].end_time, &end_time_struct);

        printf("%s - %s (%s - %s)\n", events[i].name, events[i].description,
            asctime(&start_time_struct), asctime(&end_time_struct));
    }
}

int main() {
    surrealist_event_scheduler();
    return 0;
}