//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_YEARS 10000
#define MAX_COMMAND_LENGTH 256

typedef struct {
    int year;
    char event[MAX_COMMAND_LENGTH];
} HistoryEvent;

typedef struct {
    HistoryEvent timeline[MAX_YEARS];
    int event_count;
} TimeTravelSimulator;

void initialize_simulator(TimeTravelSimulator *simulator) {
    simulator->event_count = 0;
}

void add_event(TimeTravelSimulator *simulator, int year, const char *event) {
    if (simulator->event_count < MAX_YEARS) {
        simulator->timeline[simulator->event_count].year = year;
        strncpy(simulator->timeline[simulator->event_count].event, event, MAX_COMMAND_LENGTH);
        simulator->timeline[simulator->event_count].event[MAX_COMMAND_LENGTH - 1] = '\0'; // Ensure null termination
        simulator->event_count++;
    } else {
        printf("Event limit reached. Cannot add more events.\n");
    }
}

void display_events(TimeTravelSimulator *simulator) {
    printf("=== Time Travel Events ===\n");
    for (int i = 0; i < simulator->event_count; i++) {
        printf("%d: %s\n", simulator->timeline[i].year, simulator->timeline[i].event);
    }
    printf("==========================\n");
}

int travel_to_year(TimeTravelSimulator *simulator, int year) {
    for (int i = 0; i < simulator->event_count; i++) {
        if (simulator->timeline[i].year == year) {
            printf("Traveling to year %d: %s\n", year, simulator->timeline[i].event);
            return 1;
        }
    }
    printf("No events found for year %d.\n", year);
    return 0;
}

void time_machine_interface(TimeTravelSimulator *simulator) {
    char command[MAX_COMMAND_LENGTH];
    int year;
    
    while (1) {
        printf("\nEnter command (add/travel/display/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "add") == 0) {
            printf("Enter year: ");
            scanf("%d", &year);
            getchar(); // Consume the newline character left in input buffer
            printf("Enter event description: ");
            fgets(command, sizeof(command), stdin);
            command[strcspn(command, "\n")] = 0; // Remove newline character
            
            add_event(simulator, year, command);
            printf("Event added for %d: %s\n", year, command);
        } else if (strcmp(command, "display") == 0) {
            display_events(simulator);
        } else if (strcmp(command, "travel") == 0) {
            printf("Enter year to travel to: ");
            scanf("%d", &year);
            getchar(); // Consume the newline character left in input buffer
            travel_to_year(simulator, year);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Time Travel Simulator.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

int main() {
    TimeTravelSimulator simulator;
    initialize_simulator(&simulator);
    
    add_event(&simulator, 1969, "Apollo 11 lands on the Moon");
    add_event(&simulator, 1989, "Fall of the Berlin Wall");
    add_event(&simulator, 2000, "Y2K scare");
    add_event(&simulator, 2020, "Global Pandemic begins");
    
    time_machine_interface(&simulator);
    
    return 0;
}