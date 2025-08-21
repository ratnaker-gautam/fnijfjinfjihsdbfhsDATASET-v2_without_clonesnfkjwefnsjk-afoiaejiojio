//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_TIME_TRAVELERS 10

typedef struct {
    int id;
    char name[50];
    int birth_year;
    int death_year;
} TimeTraveler;

typedef struct {
    int year;
    char description[100];
} Event;

TimeTraveler time_travelers[MAX_TIME_TRAVELERS];
Event events[MAX_EVENTS];
int num_time_travelers = 0;
int num_events = 0;

void add_time_traveler(int id, char* name, int birth_year, int death_year) {
    time_travelers[num_time_travelers].id = id;
    strcpy(time_travelers[num_time_travelers].name, name);
    time_travelers[num_time_travelers].birth_year = birth_year;
    time_travelers[num_time_travelers].death_year = death_year;
    num_time_travelers++;
}

void add_event(int year, char* description) {
    events[num_events].year = year;
    strcpy(events[num_events].description, description);
    num_events++;
}

int main() {
    srand(time(0));

    add_time_traveler(1, "Alice", 1990, 2100);
    add_time_traveler(2, "Bob", 1985, 2050);
    add_time_traveler(3, "Charlie", 2000, 2075);

    add_event(2010, "First flight of the SpaceX Dragon spacecraft");
    add_event(2020, "COVID-19 pandemic begins");
    add_event(2050, "First manned mission to Mars");

    int num_rounds = rand() % 10 + 1;

    for (int i = 0; i < num_rounds; i++) {
        int traveler_id = rand() % MAX_TIME_TRAVELERS;
        TimeTraveler* traveler = &time_travelers[traveler_id];

        int destination_year = rand() % (traveler->death_year - traveler->birth_year + 1) + traveler->birth_year;

        for (int j = 0; j < num_events; j++) {
            Event* event = &events[j];

            if (event->year >= destination_year) {
                printf("%s traveled to the year %d and witnessed the event: %s\n", traveler->name, event->year, event->description);
                break;
            }
        }
    }

    return 0;
}