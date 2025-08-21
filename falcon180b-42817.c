//Falcon-180B DATASET v1.0 Category: System event logger ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 100

typedef struct {
    char message[MAX_LOG_SIZE];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_SIZE];
int log_index = 0;

void log_message(char* message) {
    time_t now = time(NULL);
    strncpy(log[log_index].message, message, MAX_LOG_SIZE - 1);
    log[log_index].message[MAX_LOG_SIZE - 1] = '\0';
    log[log_index].timestamp = now;
    log_index++;
    if (log_index >= MAX_LOG_SIZE) {
        log_index = 0;
    }
}

void print_log() {
    time_t now = time(NULL);
    printf("Log entries:\n");
    printf("------------------------\n");
    int i = 0;
    for (i = 0; i < MAX_LOG_SIZE; i++) {
        if (log[i].timestamp > now - 60) {
            printf("%s\n", log[i].message);
        }
    }
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    if (random_number == 42) {
        printf("The answer to the ultimate question of life, the universe, and everything is 42.\n");
    } else {
        printf("The answer to the ultimate question of life, the universe, and everything is not 42.\n");
    }

    log_message("Random number generated:");
    printf("%d\n", random_number);

    print_log();

    return 0;
}