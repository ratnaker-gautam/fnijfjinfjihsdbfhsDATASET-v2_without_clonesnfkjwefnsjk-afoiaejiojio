//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_SIZE 10
#define MAX_EVENT_LEN 100

typedef struct {
    char event[MAX_EVENT_LEN];
    time_t timestamp;
} LogEvent;

LogEvent log_buffer[LOG_SIZE];
int log_index = 0;

void log_message(const char* message) {
    if (log_index >= LOG_SIZE) {
        fprintf(stderr, "Log buffer is full. Dropping event.\n");
        return;
    }

    time_t now = time(NULL);

    strcpy(log_buffer[log_index].event, message);
    log_buffer[log_index].timestamp = now;

    log_index++;
    if (log_index >= LOG_SIZE) log_index = 0;
}

void print_log() {
    int i;
    time_t now = time(NULL);

    printf("\nCurrent Time: %s", ctime(&now));
    printf("\n--------------- LOG ---------------\n");

    for (i = log_index; i > 0; i--) {
        printf("Event: %s\n", log_buffer[i].event);
        printf("Timestamp: %s", ctime(&log_buffer[i].timestamp));
        printf("\n");
    }

    for (i = 0; i < log_index; i++) {
        printf("Event: %s\n", log_buffer[i].event);
        printf("Timestamp: %s", ctime(&log_buffer[i].timestamp));
        printf("\n");
    }

    printf("-------------------------------------\n");
}

int main() {
    srand(time(NULL));

    while (1) {
        int rand_num = rand() % 3;

        switch (rand_num) {
            case 0:
                log_message("Event A occurred.");
                break;
            case 1:
                log_message("Event B occurred.");
                break;
            case 2:
                log_message("Event C occurred.");
                break;
            default:
                log_message("An error occurred.");
                break;
        }

        sleep(rand() % 5 + 1);
    }

    print_log();

    return EXIT_SUCCESS;
}