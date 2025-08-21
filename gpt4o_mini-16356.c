//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define LOG_FILE "user_activity.log"
#define MAX_URL_LENGTH 256
#define MAX_USER_LENGTH 256
#define MAX_ACTION_LENGTH 256

typedef struct {
    char user[MAX_USER_LENGTH];
    char url[MAX_URL_LENGTH];
    char action[MAX_ACTION_LENGTH];
    time_t timestamp;
} UserAction;

void log_action(const UserAction *action) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for writing.\n");
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "User: %s | URL: %s | Action: %s | Time: %s",
            action->user, action->url, action->action, ctime(&(action->timestamp)));
    fclose(file);
}

void simulate_user_interaction() {
    const char *users[] = {"Alice", "Bob", "Charlie"};
    const char *urls[] = {
        "http://darkforest.com/home",
        "http://darkforest.com/creatures",
        "http://darkforest.com/mysteries",
        "http://darkforest.com/quests"
    };
    const char *actions[] = {"View", "Click", "Edit", "Explore"};

    srand(time(NULL));
    for (int i = 0; i < 10; ++i) {
        UserAction action;
        strcpy(action.user, users[rand() % 3]);
        strcpy(action.url, urls[rand() % 4]);
        strcpy(action.action, actions[rand() % 4]);
        action.timestamp = time(NULL);

        log_action(&action);
        sleep(1); // Simulating user delay
    }
}

void display_log() {
    printf("User Activity Log:\n\n");
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for reading.\n");
        return;
    }
    
    char line[512];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main() {
    printf("Welcome to the Dark Forest Browser Plugin Simulation!\n");
    printf("Simulating user interactions...\n");

    simulate_user_interaction();

    printf("Interactions logged. Displaying log:\n");
    display_log();

    return 0;
}