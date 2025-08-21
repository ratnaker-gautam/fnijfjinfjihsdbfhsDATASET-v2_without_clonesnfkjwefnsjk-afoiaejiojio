//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 1000
#define MAX_NAMES 1000
#define MAX_LOCATIONS 1000
#define MAX_ORGANIZATIONS 1000
#define MAX_EVENTS 1000

typedef struct {
    char name[MAX_CONSPIRACY_LENGTH];
    char location[MAX_CONSPIRACY_LENGTH];
    char organization[MAX_CONSPIRACY_LENGTH];
    char event[MAX_CONSPIRACY_LENGTH];
} Conspiracy;

Conspiracy conspiracies[MAX_CONSPIRACY_LENGTH];

int conspiracy_count = 0;

void generate_conspiracy() {
    char *names[MAX_NAMES];
    char *locations[MAX_LOCATIONS];
    char *organizations[MAX_ORGANIZATIONS];
    char *events[MAX_EVENTS];

    int name_count = 0;
    int location_count = 0;
    int organization_count = 0;
    int event_count = 0;

    srand(time(NULL));

    while (name_count < 5) {
        char name[MAX_CONSPIRACY_LENGTH];
        sprintf(name, "Name %d", name_count + 1);
        names[name_count] = strdup(name);
        name_count++;
    }

    while (location_count < 5) {
        char location[MAX_CONSPIRACY_LENGTH];
        sprintf(location, "Location %d", location_count + 1);
        locations[location_count] = strdup(location);
        location_count++;
    }

    while (organization_count < 5) {
        char organization[MAX_CONSPIRACY_LENGTH];
        sprintf(organization, "Organization %d", organization_count + 1);
        organizations[organization_count] = strdup(organization);
        organization_count++;
    }

    while (event_count < 5) {
        char event[MAX_CONSPIRACY_LENGTH];
        sprintf(event, "Event %d", event_count + 1);
        events[event_count] = strdup(event);
        event_count++;
    }

    char conspiracy_name[MAX_CONSPIRACY_LENGTH];
    sprintf(conspiracy_name, "Conspiracy %d", conspiracy_count + 1);
    strcpy(conspiracies[conspiracy_count].name, conspiracy_name);

    int i;
    for (i = 0; i < 5; i++) {
        int which = rand() % 5;
        strcpy(conspiracies[conspiracy_count].location, locations[which]);
        strcpy(conspiracies[conspiracy_count].organization, organizations[which]);
        strcpy(conspiracies[conspiracy_count].event, events[which]);
    }

    conspiracy_count++;
}

int main() {
    int i;
    for (i = 0; i < 10; i++) {
        generate_conspiracy();
    }

    for (i = 0; i < conspiracy_count; i++) {
        printf("Conspiracy %d:\n", i + 1);
        printf("Name: %s\n", conspiracies[i].name);
        printf("Location: %s\n", conspiracies[i].location);
        printf("Organization: %s\n", conspiracies[i].organization);
        printf("Event: %s\n\n", conspiracies[i].event);
    }

    return 0;
}