//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100
#define MAX_THEORY_LENGTH 200
#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 50

struct theory {
    char name[MAX_THEORY_LENGTH];
    char events[MAX_EVENTS][MAX_EVENT_LENGTH];
    int num_events;
};

struct event {
    char name[MAX_EVENT_LENGTH];
    char details[MAX_EVENT_LENGTH];
};

void generate_theory(struct theory *theory) {
    theory->num_events = rand() % MAX_EVENTS + 1;
    for (int i = 0; i < theory->num_events; i++) {
        struct event event;
        strcpy(event.name, "");
        strcpy(event.details, "");
        int name_len = rand() % MAX_EVENT_LENGTH + 1;
        int details_len = rand() % MAX_EVENT_LENGTH + 1;
        for (int j = 0; j < name_len; j++) {
            event.name[j] = rand() % 26 + 'a';
        }
        for (int j = 0; j < details_len; j++) {
            event.details[j] = rand() % 26 + 'a';
        }
        strcat(theory->events[i], event.name);
        strcat(theory->events[i], ": ");
        strcat(theory->events[i], event.details);
        strcat(theory->events[i], "\n");
    }
}

int main() {
    srand(time(NULL));
    struct theory theory;
    generate_theory(&theory);
    printf("Conspiracy Theory: %s\n", theory.name);
    for (int i = 0; i < theory.num_events; i++) {
        printf("%s", theory.events[i]);
    }
    return 0;
}