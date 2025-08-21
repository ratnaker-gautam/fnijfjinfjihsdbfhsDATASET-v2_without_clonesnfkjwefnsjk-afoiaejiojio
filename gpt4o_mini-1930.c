//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_EVENTS 10
#define TIME_TRAVEL_COST 10

typedef struct {
    char description[100];
    int year;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} TimeMachine;

void initialize_time_machine(TimeMachine *tm);
void add_event(TimeMachine *tm, const char *description, int year);
void list_events(TimeMachine *tm);
void travel_in_time(TimeMachine *tm, int *energy);

int main() {
    TimeMachine tm;
    int energy = 50; // Initial energy level
    char choice[3];

    initialize_time_machine(&tm);
    add_event(&tm, "Neural Interface Invention", 2042);
    add_event(&tm, "First AI Uprising", 2077);
    add_event(&tm, "Cybernetic Enhancements Become Mainstream", 2065);
    add_event(&tm, "MegaCorp Takeover", 2083);
    add_event(&tm, "Revolution Against the Corporations", 2099);
    
    printf("Welcome to the Cyberpunk Time Travel Simulator!\n");
    printf("You have %d energy units to travel through time.\n", energy);

    while (1) {
        printf("\nChoose an option:\n");
        printf("1. List Events\n");
        printf("2. Travel in Time\n");
        printf("3. Exit\n");
        printf("Your choice: ");
        scanf("%s", choice);
        
        if (strcmp(choice, "1") == 0) {
            list_events(&tm);
        } else if (strcmp(choice, "2") == 0) {
            travel_in_time(&tm, &energy);
        } else if (strcmp(choice, "3") == 0) {
            printf("Exiting the simulator. Safe travels!\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

void initialize_time_machine(TimeMachine *tm) {
    tm->count = 0;
}

void add_event(TimeMachine *tm, const char *description, int year) {
    if (tm->count < MAX_EVENTS) {
        strcpy(tm->events[tm->count].description, description);
        tm->events[tm->count].year = year;
        tm->count++;
    } else {
        printf("Maximum event capacity reached!\n");
    }
}

void list_events(TimeMachine *tm) {
    printf("\nUpcoming Historical Events in Cyberpunk World:\n");
    for (int i = 0; i < tm->count; i++) {
        printf("Event %d: %s in %d\n", i + 1, tm->events[i].description, tm->events[i].year);
    }
}

void travel_in_time(TimeMachine *tm, int *energy) {
    int choice;
    printf("Select an event to travel to (1 to %d): ", tm->count);
    scanf("%d", &choice);

    if (choice < 1 || choice > tm->count) {
        printf("Invalid selection. Unable to travel.\n");
        return;
    }

    if (*energy < TIME_TRAVEL_COST) {
        printf("Not enough energy to travel. Please recharge!\n");
        return;
    }

    *energy -= TIME_TRAVEL_COST;
    printf("Traveling to %d: %s...\n", tm->events[choice - 1].year, tm->events[choice - 1].description);
    sleep(2);  // Simulate time travel delay
    printf("You have arrived in the year %d!\n", tm->events[choice - 1].year);
    printf("Energy left: %d\n", *energy);
}