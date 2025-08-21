//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_YEARS 5000
#define MAX_EVENTS 100
#define TIME_TRAVELER_INIT "Traveler_001"
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int year;
    char description[200];
} Event;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int current_year;
    Event timeline[MAX_EVENTS];
    int event_count;
} TimeTraveler;

void initialize_time_traveler(TimeTraveler *traveler) {
    strncpy(traveler->name, TIME_TRAVELER_INIT, MAX_NAME_LENGTH);
    traveler->current_year = 2023; // Starting year
    traveler->event_count = 0;
}

void travel_to_year(TimeTraveler *traveler, int year) {
    if (year < 0 || year > MAX_YEARS) {
        printf("Error: Year out of bounds!\n");
        return;
    }
    
    printf("%s travels from %d to %d.\n", traveler->name, traveler->current_year, year);
    traveler->current_year = year;
    
    // Log the event of traveling
    if (traveler->event_count < MAX_EVENTS) {
        snprintf(traveler->timeline[traveler->event_count].name, MAX_NAME_LENGTH, "%s", traveler->name);
        traveler->timeline[traveler->event_count].year = year;
        snprintf(traveler->timeline[traveler->event_count].description, sizeof(traveler->timeline[traveler->event_count].description),
                 "Traveling to year %d.", year);
        traveler->event_count++;
    } else {
        printf("Event log is full. Cannot log this travel.\n");
    }
}

void create_event(TimeTraveler *traveler, const char *description) {
    if (traveler->event_count < MAX_EVENTS) {
        snprintf(traveler->timeline[traveler->event_count].name, MAX_NAME_LENGTH, "%s", traveler->name);
        traveler->timeline[traveler->event_count].year = traveler->current_year;
        snprintf(traveler->timeline[traveler->event_count].description, sizeof(traveler->timeline[traveler->event_count].description),
                 "%s", description);
        traveler->event_count++;
    } else {
        printf("Event log is full. Cannot log this event.\n");
    }
}

void display_timeline(const TimeTraveler *traveler) {
    printf("\nTimeline for %s:\n", traveler->name);
    for (int i = 0; i < traveler->event_count; i++) {
        printf("Year: %d - Event: %s\n", traveler->timeline[i].year, traveler->timeline[i].description);
    }
}

void simulate_post_apocalypse(TimeTraveler *traveler) {
    printf("%s awakens in a post-apocalyptic world!\n", traveler->name);
    printf("Years have passed. The year is %d.\n", traveler->current_year);
    
    create_event(traveler, "Witnessing the desolation of Earth.");
    travel_to_year(traveler, 2050);
    create_event(traveler, "Survivors forming bands for protection.");
    travel_to_year(traveler, 2100);
    create_event(traveler, "Finding ancient technology.");
    travel_to_year(traveler, 2200);
    create_event(traveler, "Establishing a new civilization.");
}

int main() {
    TimeTraveler traveler;
    
    initialize_time_traveler(&traveler);
    simulate_post_apocalypse(&traveler);
    
    travel_to_year(&traveler, 3000);
    create_event(&traveler, "Discovering remnants of the old world.");
    
    travel_to_year(&traveler, 4000);
    create_event(&traveler, "The world has healed, nature reclaims.");
    
    display_timeline(&traveler);
    
    return 0;
}