//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_CHARACTERS 10

typedef struct {
    char name[50];
    int birth_year;
    int death_year;
} Character;

typedef struct {
    int year;
    char *description;
} Event;

Character characters[MAX_CHARACTERS];
Event events[MAX_EVENTS];
int num_characters = 0;
int num_events = 0;

void add_character(char *name, int birth_year, int death_year) {
    if (num_characters >= MAX_CHARACTERS) {
        printf("Error: Too many characters.\n");
        return;
    }
    strcpy(characters[num_characters].name, name);
    characters[num_characters].birth_year = birth_year;
    characters[num_characters].death_year = death_year;
    num_characters++;
}

void add_event(int year, char *description) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        return;
    }
    events[num_events].year = year;
    events[num_events].description = description;
    num_events++;
}

int main() {
    // Add characters
    add_character("Romeo", 1564, 1616);
    add_character("Juliet", 1570, 1600);

    // Add events
    add_event(1594, "Romeo is born.");
    add_event(1596, "Juliet is born.");
    add_event(1597, "Romeo's family moves to Verona.");
    add_event(1600, "Juliet dies.");
    add_event(1616, "Romeo dies.");

    // Time travel simulation
    int current_year = 1594;
    while (current_year <= 1616) {
        printf("Current year: %d\n", current_year);
        for (int i = 0; i < num_events; i++) {
            if (events[i].year == current_year) {
                printf("%s\n", events[i].description);
            }
        }
        for (int j = 0; j < num_characters; j++) {
            if (current_year >= characters[j].birth_year &&
                current_year <= characters[j].death_year) {
                printf("%s is alive.\n", characters[j].name);
            }
        }
        printf("\n");
        current_year++;
    }

    return 0;
}