//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_EVENT_LEN 1024
#define MAX_EVENTS 1024

typedef struct {
    char event_type[32];
    char event_message[1024];
    long long event_time;
} event_t;

static void surprise_event_logger(int event_type, const char *message) {
    event_t event;
    event.event_type[0] = 'S'; // Surprise!
    strcpy(event.event_message, message);
    event.event_time = clock();
    // Write the event to the log file
    FILE *log_file = fopen("surprise_log.txt", "a");
    fprintf(log_file, "%llu %s %s\n", event.event_time, event.event_type, event.event_message);
    fclose(log_file);
}

int main() {
    // Register surprise events
    surprise_event_logger(1, "Hello, world!");
    surprise_event_logger(2, "This is a test event!");
    surprise_event_logger(3, "I can't believe it!");

    // Wait for some time to generate more events
    sleep(5);

    // Register more surprise events
    surprise_event_logger(4, "Wow, this is amazing!");
    surprise_event_logger(5, "I'm so surprised!");

    // Read the log file
    FILE *log_file = fopen("surprise_log.txt", "r");
    char line[1024];
    while (fgets(line, sizeof(line), log_file)) {
        printf("%s", line);
    }
    fclose(log_file);

    return 0;
}