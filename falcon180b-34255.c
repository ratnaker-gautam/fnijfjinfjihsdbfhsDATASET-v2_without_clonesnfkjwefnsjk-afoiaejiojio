//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_NAME_LENGTH 50

typedef struct {
    char name[MAX_EVENT_NAME_LENGTH];
    double probability;
    int count;
} Event;

void generate_event_name(char *name, int length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < length; i++) {
        name[i] = charset[rand() % strlen(charset)];
    }
    name[length] = '\0';
}

int main() {
    srand(time(NULL));

    Event events[MAX_EVENTS];
    int num_events = 0;

    while (num_events < MAX_EVENTS) {
        generate_event_name(events[num_events].name, rand() % MAX_EVENT_NAME_LENGTH + 1);
        events[num_events].probability = rand() % 101;
        events[num_events].count = 0;
        num_events++;
    }

    int num_aliens = 0;
    int num_invasions = 0;

    while (num_invasions < 10) {
        int event_index = rand() % num_events;
        if (events[event_index].probability > rand() % 101) {
            printf("Event: %s\n", events[event_index].name);
            num_aliens++;
            num_invasions++;
        }
    }

    double invasion_probability = (double)num_invasions / num_events * 100;
    printf("Invasion probability: %.2f%%\n", invasion_probability);

    return 0;
}