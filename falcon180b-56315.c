//Falcon-180B DATASET v1.0 Category: System event logger ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_LOG_SIZE (1024*1024) // 1 MB
#define LOG_FILE "event_log.txt"

typedef struct {
    char event[64];
    time_t timestamp;
} Event;

static FILE *log_file = NULL;
static int log_file_size = 0;

void init_logger() {
    log_file = fopen(LOG_FILE, "a+");
    if (log_file == NULL) {
        fprintf(stderr, "Failed to open log file\n");
        exit(1);
    }

    struct stat log_stat;
    fstat(fileno(log_file), &log_stat);
    log_file_size = log_stat.st_size;
}

void log_event(const char *event) {
    if (log_file_size >= MAX_LOG_SIZE) {
        fprintf(stderr, "Log file is full\n");
        return;
    }

    Event e;
    strcpy(e.event, event);
    e.timestamp = time(NULL);

    fseek(log_file, log_file_size, SEEK_SET);
    fwrite(&e, sizeof(Event), 1, log_file);
    fflush(log_file);

    log_file_size += sizeof(Event);
}

void close_logger() {
    fclose(log_file);
}

int main() {
    init_logger();

    for (int i = 0; i < 100; i++) {
        char event[64];
        sprintf(event, "Event %d", i);
        log_event(event);
        sleep(1);
    }

    close_logger();

    return 0;
}