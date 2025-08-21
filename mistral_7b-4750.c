//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_PEOPLE 10
#define NUM_PLACES 7
#define NUM_EVENTS 5

typedef struct {
    char name[50];
} Person;

typedef struct {
    char name[50];
} Place;

typedef struct {
    char name[50];
    int year;
} Event;

Person people[NUM_PEOPLE] = {{"Alice B. Toklas", "Alice B. Toklas"}, {"The Illuminati", "Secret Society"}, {"JFK", "35th President"}, {"Elon Musk", "CEO of SpaceX"}, {"The Queen of England", "Monarch"}, {"Marilyn Monroe", "Actress"}, {"Nikola Tesla", "Inventor"}};
Place places[NUM_PLACES] = {{"Area 51", "Nevada, USA"}, {"The Pyramids of Egypt", "Egypt"}, {"The Bermuda Triangle", "Atlantic Ocean"}, {"The Vatican City", "Italy"}, {"The Moon", "Space"}, {"The Great Barrier Reef", "Australia"}, {"The Sphinx", "Egypt"}};
Event events[NUM_EVENTS] = {{"The Roswell Incident", 1947}, {"The Assassination of JFK", 1963}, {"The Discovery of Penicillin", 1928}, {"The Great Fire of London", 1666}, {"The Sinking of the Titanic", 1912}};

void generate_theory(void);

int main(void) {
    srand(time(NULL));
    generate_theory();
    return 0;
}

void generate_theory(void) {
    int person_index, place_index, event_index;

    printf("Conspiracy Theory:\n");
    printf("--------------------\n");

    person_index = rand() % NUM_PEOPLE;
    place_index = rand() % NUM_PLACES;
    event_index = rand() % NUM_EVENTS;

    printf("%s, a member of the %s, was involved in the %s of %s.\n", people[person_index].name, places[place_index].name, events[event_index].name, places[place_index].name);

    if (strcmp(people[person_index].name, "The Illuminati") == 0) {
        printf("They used their vast knowledge and resources to cover up the true cause of the %s.\n", events[event_index].name);
    } else if (strcmp(people[person_index].name, "Marilyn Monroe") == 0) {
        printf("She was actually an undercover agent sent to infiltrate the %s and gather intel.\n", places[place_index].name);
    } else {
        printf("It is said that they were really behind the %s, using it as a cover for their true intentions.\n", events[event_index].name);
    }

    printf("The truth about this theory is still hidden from the masses, but the clues are there for those who dare to look.\n");
}