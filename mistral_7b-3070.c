//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_CONSPIRACY_LENGTH 200
#define NUM_CONSPIRACIES 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char conspiracy[MAX_CONSPIRACY_LENGTH];
} Person;

void generate_conspiracy(Person *person) {
    char *themes[] = {
        "aliens",
        "lizard people",
        "illuminati",
        "new world order",
        "satanic rituals",
        "mind control",
        "government cover-ups",
        "reptilian overlords",
        "aliens impersonating gods",
        "interdimensional beings"
    };

    int theme_index = rand() % 10;
    char *theme = themes[theme_index];

    int event_index = rand() % 5;
    char *events[] = {
        "abducted and probed",
        "witnessed a UFO landing",
        "received secret messages",
        "saw a shadowy figure",
        "heard strange noises"
    };

    int detail_index = rand() % 3;
    char *details[] = {
        "in a deserted area",
        "during a full moon",
        "at the stroke of midnight"
    };

    int name_length = strlen(person->name);
    sprintf(person->conspiracy, "%s was involved in a %s %s. %s%s", person->name, theme, events[event_index], details[detail_index], event_index > 2 ? "." : ":");
}

int main() {
    srand(time(NULL));

    Person people[NUM_CONSPIRACIES];

    for (int i = 0; i < NUM_CONSPIRACIES; i++) {
        sprintf(people[i].name, "Person %d", i + 1);
        generate_conspiracy(&people[i]);
        printf("%s\n", people[i].conspiracy);
    }

    return 0;
}