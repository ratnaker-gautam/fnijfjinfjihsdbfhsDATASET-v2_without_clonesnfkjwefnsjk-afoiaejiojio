//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define LOG_FILE "event_logger.log"

typedef struct _log_entry {
    time_t timestamp;
    char message[MAX_LOG_SIZE];
} log_entry;

void log_message(const char *message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }

    time_t current_time = time(NULL);
    log_entry entry = {current_time, ""};
    strftime(entry.message, sizeof(entry.message), "%Y-%m-%d %H:%M:%S - %s: ", localtime(&current_time));
    strcat(entry.message, message);

    fwrite(&entry, sizeof(log_entry), 1, log_file);
    fclose(log_file);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char event[32];
        switch (rand() % 3) {
            case 0:
                strcpy(event, "User logged in");
                break;
            case 1:
                strcpy(event, "File created: test.txt");
                break;
            case 2:
                strcpy(event, "Error: out of memory");
                break;
        }

        log_message(event);
        sleep(1);
    }

    return 0;
}