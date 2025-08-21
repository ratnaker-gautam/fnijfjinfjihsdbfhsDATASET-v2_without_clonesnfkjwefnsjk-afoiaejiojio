//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Constellation names and their corresponding colors
const char *constellations[] = {
    [0] = "Orion\033[35m",
    [1] = "Cassiopeia\033[31m",
    [2] = "Andromeda\033[33m",
    [3] = "Polaris\033[37m",
    [4] = "Cygnus\033[34m",
    [5] = "Leo\033[31m",
    [6] = "Scorpius\033[31m",
    [7] = "Aquarius\033[36m"
};

// Structure for logging events
typedef struct {
    time_t timestamp;
    int constellation_index;
} EventLog;

// Function to get a random constellation index
int get_random_constellation() {
    return rand() % (sizeof(constellations) / sizeof(constellations[0]));
}

// Function to log an event with a random constellation
void log_event(const char *event) {
    EventLog log;
    time_t now;

    time(&now);
    log.timestamp = now;
    log.constellation_index = get_random_constellation();

    printf("\033[1m%s: %s\n", constellations[log.constellation_index], event);
}

// Main function
int main() {
    srand(time(NULL));

    // Log 10 unique events with random constellations
    for (int i = 0; i < 10; i++) {
        const char *events[] = {
            "A new star was born\0",
            "A meteor crossed the sky\0",
            "The moon shone brightly\0",
            "A comet appeared\0",
            "The northern lights danced\0",
            "A shooting star fell\0",
            "The planets aligned\0",
            "A solar flare erupted\0",
            "A black hole was discovered\0",
            "An alien spacecraft landed\0"
        };

        log_event(events[i]);
        sleep(rand() % 5 + 2); // Random delay between events
    }

    return 0;
}