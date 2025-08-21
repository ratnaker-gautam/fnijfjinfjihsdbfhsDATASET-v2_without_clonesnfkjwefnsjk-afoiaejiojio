//Code Llama-13B DATASET v1.0 Category: Time Travel Simulator ; Style: rigorous
/*
 * Time Travel Simulator
 *
 * This program simulates the concept of time travel, allowing the user to
 * travel through time and experience different eras.
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>

// Define the different eras
enum eras {
    PRESENT,
    PAST,
    FUTURE
};

// Define the time travel machine structure
struct time_travel_machine {
    enum eras era;
    int year;
    char *location;
};

// Define the functions
void init_time_travel_machine(struct time_travel_machine *machine) {
    machine->era = PRESENT;
    machine->year = 2023;
    machine->location = "Earth";
}

void travel_to_past(struct time_travel_machine *machine, int years) {
    machine->era = PAST;
    machine->year -= years;
}

void travel_to_future(struct time_travel_machine *machine, int years) {
    machine->era = FUTURE;
    machine->year += years;
}

void print_time_travel_machine_status(struct time_travel_machine *machine) {
    printf("Time travel machine status:\n");
    printf("Era: %s\n", machine->era == PRESENT ? "Present" : machine->era == PAST ? "Past" : "Future");
    printf("Year: %d\n", machine->year);
    printf("Location: %s\n", machine->location);
}

int main() {
    struct time_travel_machine machine;

    init_time_travel_machine(&machine);

    // Travel to the past
    travel_to_past(&machine, 10);
    print_time_travel_machine_status(&machine);

    // Travel to the future
    travel_to_future(&machine, 20);
    print_time_travel_machine_status(&machine);

    return 0;
}