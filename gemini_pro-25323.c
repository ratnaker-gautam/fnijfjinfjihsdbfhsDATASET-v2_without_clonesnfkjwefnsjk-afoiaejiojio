//GEMINI-pro DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Array of conspiracy theories
const char *conspiracy_theories[] = {
    "The Earth is flat.",
    "The moon landing was faked.",
    "Elvis Presley is still alive.",
    "Aliens control the world.",
    "Time travel is real.",
    "The Illuminati is a real organization.",
    "9/11 was an inside job.",
    "The JFK assassination was a conspiracy.",
    "The Pentagon knows about aliens.",
    "The government is hiding the truth about UFOs."
};

// Array of random events
const char *random_events[] = {
    "a plane crash",
    "a train derailment",
    "a car accident",
    "a natural disaster",
    "a terrorist attack",
    "a mass shooting",
    "a political scandal",
    "a celebrity death",
    "a financial collapse",
    "a war"
};

// Array of random people
const char *random_people[] = {
    "the president",
    "the pope",
    "the queen",
    "a celebrity",
    "a politician",
    "a scientist",
    "a doctor",
    "a lawyer",
    "a teacher",
    "a student"
};

// Function to generate a random conspiracy theory
char *generate_conspiracy_theory() {
    // Get a random conspiracy theory
    int conspiracy_index = rand() % 10;
    const char *conspiracy_theory = conspiracy_theories[conspiracy_index];

    // Get a random event
    int event_index = rand() % 10;
    const char *random_event = random_events[event_index];

    // Get a random person
    int person_index = rand() % 10;
    const char *random_person = random_people[person_index];

    // Generate the conspiracy theory
    char *conspiracy = malloc(256);
    sprintf(conspiracy, "%s is responsible for %s because %s.", random_person, random_event, conspiracy_theory);

    return conspiracy;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate 10 conspiracy theories
    for (int i = 0; i < 10; i++) {
        char *conspiracy = generate_conspiracy_theory();
        printf("%s\n", conspiracy);
        free(conspiracy);
    }

    return 0;
}