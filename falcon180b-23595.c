//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_NAME_LENGTH 50
#define MAX_EVENT_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_EVENT_NAME_LENGTH];
    char description[MAX_EVENT_DESCRIPTION_LENGTH];
    time_t time;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void add_event(char* name, char* description, time_t time) {
    events[num_events].name[0] = '\0';
    events[num_events].description[0] = '\0';
    strncpy(events[num_events].name, name, MAX_EVENT_NAME_LENGTH - 1);
    strncpy(events[num_events].description, description, MAX_EVENT_DESCRIPTION_LENGTH - 1);
    events[num_events].time = time;
    num_events++;
}

void print_events() {
    printf("Events:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", events[i].name, events[i].description);
    }
}

int main() {
    srand(time(NULL));
    add_event("Big Bang", "The beginning of the universe.", -13.8e9);
    add_event("Formation of Earth", "The formation of our planet.", -4.54e9);
    add_event("First Life on Earth", "The first living organisms appear.", -3.8e9);
    add_event("Dinosaurs", "The age of dinosaurs begins.", -2.3e8);
    add_event("Extinction of Dinosaurs", "The extinction of the dinosaurs.", -6.5e7);
    add_event("Rise of Mammals", "The rise of mammals after the extinction of dinosaurs.", -6.3e7);
    add_event("Evolution of Humans", "The evolution of the human species.", -2e6);
    add_event("Invention of Fire", "The invention of fire by early humans.", -1e6);
    add_event("Invention of Wheel", "The invention of the wheel by early humans.", -5e3);
    add_event("Industrial Revolution", "The beginning of the industrial revolution.", -2e3);
    add_event("First Flight", "The first powered flight by the Wright Brothers.", -1.1e3);
    add_event("First Moon Landing", "The first moon landing by Apollo 11.", -4.5e2);
    add_event("Invention of Internet", "The invention of the internet.", -3.6e2);
    add_event("First Self-Driving Car", "The first self-driving car by Google.", -1.1e2);
    print_events();
    return 0;
}