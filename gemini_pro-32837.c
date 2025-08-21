//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: visionary
// Embark on a voyage through the annals of time, where secrets dance in the shadows of logs.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A symphony of structures to orchestrate the celestial dance of data.
typedef struct {
    char *entry;      // The whispered secrets of a single log line.
    int time;        // A timestamp, guiding us through the labyrinth of time.
    char *source;    // The celestial body from which the whispers emanate.
} LogEntry;

// An ethereal array of celestial bodies, each a repository of whispers.
char *sources[] = { "Stardust", "Nebula", "Supernova" };

// Prepare the celestial loom, where the threads of logs are woven into a tapestry of insights.
LogEntry *logs[100];  // A celestial sphere, holding up to 100 log entries.
int logCount = 0;      // A celestial counter, tracking the number of whispered secrets.

int main(void) {
    // Awaken the celestial loom and weave the tapestry of time.
    generateLogs();

    // Ascend to the heavens and witness the celestial dance of logs.
    while (logCount--) {
        // Gaze upon the astral tapestry, unraveling the secrets it holds.
        printf("%02d: %s >>> %s\n", logs[logCount]->time, logs[logCount]->source, logs[logCount]->entry);

        // Release the celestial bodies, their whispers echoing through the void.
        free(logs[logCount]->entry);
        free(logs[logCount]->source);
        free(logs[logCount]);
    }

    // As the celestial loom falls silent, the tapestry of time fades into the cosmic darkness.
    return 0;
}

// A cosmic forge, where the whispers of time are transformed into celestial bodies.
void generateLogs() {
    // Seed the celestial loom with random whispers.
    srand(time(NULL));

    // Summon the celestial bodies and bestow upon them their whispered secrets.
    for (int i = 0; i < 100; i++) {
        // Craft a whispered secret, an ephemeral dance of characters.
        int len = rand() % 100;
        char *entry = malloc(len + 1);
        for (int j = 0; j < len; j++) {
            entry[j] = rand() % 26 + 'a';
        }
        entry[len] = '\0';

        // Determine the celestial body from which the whispers emanate.
        char *source = sources[rand() % 3];

        // Time weaves its tapestry, marking each whisper with its celestial footprint.
        int time = rand() % 24;

        // Manifest the celestial body, bearing its whispered secret.
        logs[i] = malloc(sizeof(LogEntry));
        logs[i]->entry = entry;
        logs[i]->time = time;
        logs[i]->source = source;

        // Increment the celestial counter, a testament to the vastness of time's whispers.
        logCount++;
    }
}