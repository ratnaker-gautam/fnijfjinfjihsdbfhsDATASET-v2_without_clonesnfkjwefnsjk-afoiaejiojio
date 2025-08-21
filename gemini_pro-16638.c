//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of events that can be simulated
#define MAX_EVENTS 100

// Define the structure of an event
typedef struct {
    int year;  // The year in which the event occurs
    char *description;  // A description of the event
} Event;

// Create an array of events
Event events[MAX_EVENTS];

// Initialize the array of events
void initialize_events() {
    // Set the year of the first event to 1900
    events[0].year = 1900;

    // Set the description of the first event
    events[0].description = "The Wright brothers make the first successful airplane flight.";

    // Set the year of the second event to 1903
    events[1].year = 1903;

    // Set the description of the second event
    events[1].description = "The Wright brothers make the first successful airplane flight across the English Channel.";

    // Set the year of the third event to 1908
    events[2].year = 1908;

    // Set the description of the third event
    events[2].description = "Henry Ford produces the first Model T automobile.";

    // Set the year of the fourth event to 1914
    events[3].year = 1914;

    // Set the description of the fourth event
    events[3].description = "World War I begins.";

    // Set the year of the fifth event to 1918
    events[4].year = 1918;

    // Set the description of the fifth event
    events[4].description = "World War I ends.";

    // Set the year of the sixth event to 1929
    events[5].year = 1929;

    // Set the description of the sixth event
    events[5].description = "The stock market crashes, marking the beginning of the Great Depression.";

    // Set the year of the seventh event to 1939
    events[6].year = 1939;

    // Set the description of the seventh event
    events[6].description = "World War II begins.";

    // Set the year of the eighth event to 1945
    events[7].year = 1945;

    // Set the description of the eighth event
    events[7].description = "World War II ends.";

    // Set the year of the ninth event to 1969
    events[8].year = 1969;

    // Set the description of the ninth event
    events[8].description = "Neil Armstrong becomes the first person to walk on the moon.";

    // Set the year of the tenth event to 1989
    events[9].year = 1989;

    // Set the description of the tenth event
    events[9].description = "The Berlin Wall falls.";
}

// Generate a random year between 1900 and 2020
int generate_random_year() {
    return rand() % 121 + 1900;
}

// Generate a random description of an event
char *generate_random_description() {
    // Create an array of possible descriptions
    char *descriptions[] = {
        "A new technology is invented.",
        "A major war begins.",
        "A major war ends.",
        "A new political leader is elected.",
        "A natural disaster occurs.",
        "A major economic event occurs."
    };

    // Select a random description from the array
    return descriptions[rand() % 6];
}

// Create a new event
Event create_event(int year, char *description) {
    // Create a new event
    Event event;

    // Set the year of the event
    event.year = year;

    // Set the description of the event
    event.description = description;

    // Return the event
    return event;
}

// Add an event to the array of events
void add_event(Event event) {
    // Find the first empty slot in the array of events
    int i;
    for (i = 0; i < MAX_EVENTS; i++) {
        if (events[i].year == 0) {
            break;
        }
    }

    // If there is an empty slot, add the event to the array
    if (i < MAX_EVENTS) {
        events[i] = event;
    }
}

// Print the array of events
void print_events() {
    // Print the header of the table
    printf("%-10s %-50s\n", "Year", "Description");

    // Print each event in the table
    int i;
    for (i = 0; i < MAX_EVENTS; i++) {
        if (events[i].year != 0) {
            printf("%-10d %-50s\n", events[i].year, events[i].description);
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the array of events
    initialize_events();

    // Generate a random number of events
    int num_events = rand() % 10 + 1;

    // Create the events
    int i;
    for (i = 0; i < num_events; i++) {
        // Generate a random year
        int year = generate_random_year();

        // Generate a random description
        char *description = generate_random_description();

        // Create the event
        Event event = create_event(year, description);

        // Add the event to the array of events
        add_event(event);
    }

    // Print the array of events
    print_events();

    return 0;
}