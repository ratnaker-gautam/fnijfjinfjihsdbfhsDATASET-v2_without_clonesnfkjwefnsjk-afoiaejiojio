//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_NAME_LEN 50
#define MAX_EVENT_DESCRIPTION_LEN 200

typedef struct {
    char name[MAX_EVENT_NAME_LEN];
    char description[MAX_EVENT_DESCRIPTION_LEN];
    time_t timestamp;
} Event;

typedef struct {
    int num_events;
    Event events[MAX_EVENTS];
} Timeline;

void add_event(Timeline* timeline, const char* name, const char* description) {
    if (timeline->num_events >= MAX_EVENTS) {
        printf("Timeline is full. Cannot add more events.\n");
        return;
    }

    Event event;
    strncpy(event.name, name, MAX_EVENT_NAME_LEN);
    strncpy(event.description, description, MAX_EVENT_DESCRIPTION_LEN);
    event.timestamp = time(NULL);

    timeline->events[timeline->num_events++] = event;
}

void print_timeline(const Timeline* timeline) {
    for (int i = 0; i < timeline->num_events; i++) {
        printf("%s: %s\n", timeline->events[i].name, timeline->events[i].description);
    }
}

int main() {
    srand(time(NULL));

    Timeline timeline;
    timeline.num_events = 0;

    // Add some random events
    add_event(&timeline, "Invention of Time Machine", "A brilliant scientist invents a time machine.");
    add_event(&timeline, "First Successful Time Travel", "The time machine is tested successfully for the first time.");
    add_event(&timeline, "Discovery of Dinosaurs", "Time travelers discover dinosaurs roaming the earth.");
    add_event(&timeline, "Preventing a Catastrophe", "Time travelers prevent a major catastrophe from happening.");
    add_event(&timeline, "Meeting Future Self", "A time traveler meets their future self.");

    printf("Initial timeline:\n");
    print_timeline(&timeline);

    // Travel back in time and modify an event
    int target_event_index = rand() % timeline.num_events;
    printf("Traveling back in time to modify event '%s'...\n", timeline.events[target_event_index].name);

    strcat(timeline.events[target_event_index].description, " (modified)");

    printf("Timeline after modification:\n");
    print_timeline(&timeline);

    // Travel forward in time to see the consequences
    printf("Traveling forward in time to see the consequences...\n");

    return 0;
}