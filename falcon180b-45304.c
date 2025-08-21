//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIALS 1000
#define MAX_EVENTS 10

struct Event {
    char *name;
    int probability;
};

int main(int argc, char *argv[]) {
    srand(time(NULL));
    printf("Alien Invasion Probability Calculator\n");
    struct Event events[MAX_EVENTS];
    int num_events = 0;

    events[num_events].name = "Alien sighting";
    events[num_events].probability = 50;
    num_events++;

    events[num_events].name = "UFO landing";
    events[num_events].probability = 20;
    num_events++;

    events[num_events].name = "Abduction";
    events[num_events].probability = 10;
    num_events++;

    events[num_events].name = "Crop circles";
    events[num_events].probability = 30;
    num_events++;

    events[num_events].name = "Government cover-up";
    events[num_events].probability = 40;
    num_events++;

    int num_trials = 0;
    while (num_trials < MAX_TRIALS) {
        int event_index = rand() % num_events;
        events[event_index].probability -= 5;
        if (events[event_index].probability < 0) {
            events[event_index].probability = 0;
        }
        num_trials++;
    }

    printf("\nProbability of alien invasion: %d%%\n", 100 - ((MAX_TRIALS - num_trials) * 5));

    return 0;
}