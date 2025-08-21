//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char timestamp[MAX_LENGTH];
    char username[MAX_LENGTH];
    char action[MAX_LENGTH];
} LogEntry;

LogEntry logs[MAX_ENTRIES];
int log_count = 0;

void log_action(const char *username, const char *action) {
    if (log_count >= MAX_ENTRIES) {
        printf("The heavens have filled—logs overflow\n");
        return;
    }
    
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);

    strftime(logs[log_count].timestamp, MAX_LENGTH, "%Y-%m-%d %H:%M:%S", tm_info);
    strncpy(logs[log_count].username, username, MAX_LENGTH - 1);
    strncpy(logs[log_count].action, action, MAX_LENGTH - 1);
    
    log_count++;
}

void display_logs() {
    if (log_count == 0) {
        printf("The void whispers: No actions logged, yet\n");
        return;
    }
    
    printf("A gallery of actions in the ethereal realm:\n");
    for (int i = 0; i < log_count; i++) {
        printf("%s | User: %s | Action: %s\n", logs[i].timestamp, logs[i].username, logs[i].action);
    }
}

void alarm_handler(int sig) {
    printf("\nA sudden realization! The system has strayed!\n");
    display_logs();
    exit(0);
}

void surreal_intrusion_detection() {
    signal(SIGINT, alarm_handler);
    
    char usernames[5][MAX_LENGTH] = {"Alice", "Bob", "Cecilia", "Dorian", "Eudora"};
    char actions[5][MAX_LENGTH] = {"logged in", "logged out", "uploaded a file", "downloaded a file", "changed password"};

    while (1) {
        int random_user = rand() % 5;
        int random_action = rand() % 5;

        log_action(usernames[random_user], actions[random_action]);
        
        printf("An echo in the void: %s %s\n", usernames[random_user], actions[random_action]);
        sleep(rand() % 3 + 1);  // Random sleep time between 1 to 3 seconds
    }
}

int main() {
    printf("Welcome to the Surreal Intrusion Detection System\n");
    srand(time(NULL));  // Seed the random number generator
    surreal_intrusion_detection();
    
    return 0;
}