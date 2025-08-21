//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TIME_MACHINE_MODEL "ChronoSphere 3000"
#define MAX_YEARS 5000

typedef struct {
    int year;
    char description[100];
} TimeEvent;

typedef struct {
    TimeEvent timeline[MAX_YEARS];
    int event_count;
} TimeMachine;

void initialize_time_machine(TimeMachine *machine) {
    machine->event_count = 0;
    printf("Welcome to %s!\n", TIME_MACHINE_MODEL);
    printf("Your time machine is ready for adventure!\n");
}

void add_time_event(TimeMachine *machine, int year, const char *description) {
    if (machine->event_count < MAX_YEARS) {
        machine->timeline[machine->event_count].year = year;
        strncpy(machine->timeline[machine->event_count].description, description, 99);
        machine->timeline[machine->event_count].description[99] = '\0'; // ensure null termination
        machine->event_count++;
        printf("Event added: %d - %s\n", year, description);
    } else {
        printf("Time travel event limit reached!\n");
    }
}

void display_time_events(const TimeMachine *machine) {
    printf("\n--- Time Events Timeline ---\n");
    for (int i = 0; i < machine->event_count; i++) {
        printf("%d: %s\n", machine->timeline[i].year, machine->timeline[i].description);
    }
}

void travel_to_year(int year) {
    printf("\n*** Traveling to the year %d... ***\n", year);
    // Assuming some time transfer magic happens here
    sleep(1);
    printf("You have arrived in %d!\n", year);
}

int main() {
    TimeMachine time_machine;
    initialize_time_machine(&time_machine);

    add_time_event(&time_machine, 1776, "Declaration of Independence");
    add_time_event(&time_machine, 1865, "End of the American Civil War");
    add_time_event(&time_machine, 1969, "First Moon Landing");
    add_time_event(&time_machine, 2020, "Global Pandemic");
    add_time_event(&time_machine, 2050, "Rise of AI");
   
    display_time_events(&time_machine);

    int chosen_year;
    printf("\nWhich year would you like to travel to? ");
    scanf("%d", &chosen_year);

    if (chosen_year < 0) {
        printf("Invalid year! Please enter a year greater than 0.\n");
    } else if (chosen_year > MAX_YEARS) {
        printf("Oops! That year is too far in the future... try something closer.\n");
    } else {
        travel_to_year(chosen_year);
    }

    printf("\n--- Time Travel Simulator ---\n");
    printf("1. View events\n2. Add a new event\n3. Travel to a specific year\n4. Exit\n");

    int choice;
    while (choice != 4) {
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            display_time_events(&time_machine);
        } else if (choice == 2) {
            int year;
            char description[100];
            printf("Enter year: ");
            scanf("%d", &year);
            printf("Enter event description: ");
            getchar(); // consume newline character
            fgets(description, sizeof(description), stdin);
            description[strcspn(description, "\n")] = '\0'; // remove newline
            add_time_event(&time_machine, year, description);
        } else if (choice == 3) {
            printf("Which year would you like to travel to? ");
            scanf("%d", &chosen_year);
            travel_to_year(chosen_year);
        } else if (choice == 4) {
            printf("Thank you for using the Time Travel Simulator. Safe travels!\n");
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}