//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp;
    char message[256];
} LogEntry;

void log_message(const char *message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }

    time_t now = time(NULL);
    LogEntry entry = {now, ""};
    strftime(entry.message, sizeof(entry.message), "%Y-%m-%d %H:%M:%S - ", &entry.timestamp);
    strcat(entry.message, message);

    fwrite(&entry, sizeof(LogEntry), 1, log_file);
    fclose(log_file);

    printf("%s", entry.message);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char event[32];
        switch (rand() % 5) {
            case 0:
                strcpy(event, "A bird sang.");
                break;
            case 1:
                strcpy(event, "The wind whispered through the trees.");
                break;
            case 2:
                strcpy(event, "A butterfly fluttered by.");
                break;
            case 3:
                strcpy(event, "The sun set gently.");
                break;
            case 4:
                strcpy(event, "A leaf fell from a tree.");
                break;
            default:
                strcpy(event, "Unknown event occurred.");
                break;
        }

        log_message(event);
        sleep(rand() % 6 + 1);
    }

    return 0;
}