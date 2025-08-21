//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1024
#define LOG_FILE "event_log.txt"

// The great cosmic event logger
void log_event(const char *event_message) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        printf("Oops! Couldn't open the log file. Make sure you have permissions, not just a wish!\n");
        return;
    }

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char time_buf[26];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(fp, "[%s] %s\n", time_buf, event_message);
    fclose(fp);
}

// A funky little function that simulates random events
void generate_random_event() {
    const char *events[] = {
        "A panda sneezed.",
        "An alien invasion happened, and they just wanted pizza.",
        "Someone tried to access the secret banana recipe.",
        "A cat successfully stepped on a keyboard while you were typing.",
        "Your coffee decided to take a vacation.",
        "Mars declared its independence, but still can't get WiFi.",
        "A squirrel attempted to rob the local bank.",
        "The lights flickered; must be ghosts playing hide and seek.",
        "A rainbow appeared, but it melted like cotton candy.",
        "Someone tried to parallel park a spaceship."
    };

    int random_index = rand() % (sizeof(events) / sizeof(events[0]));
    log_event(events[random_index]);
}

// The main event framework that holds the universe together!
int main() {
    srand(time(NULL)); // Seed our random number generator like a pro

    printf("Welcome to the Galactic Event Logger 3000!\n");
    printf("Prepare yourself for an interdimensional ride through your eventful life...\n\n");

    // Main looping event logger
    while (1) {
        char input[MAX_LOG_SIZE];

        printf("Press Enter to log a random event or type 'exit' to stop: ");
        fgets(input, MAX_LOG_SIZE, stdin);
        input[strcspn(input, "\n")] = 0; // Removes newline character from input

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Galactic Event Logger. Remember, the universe will keep expanding without you!\n");
            break;
        }

        generate_random_event();
        printf("Event logged! Check your log file like a true space explorer!\n");
    }

    return 0;
}