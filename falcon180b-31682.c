//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LOG_SIZE (1024 * 1024 * 10) // 10MB
#define LOG_FILE_NAME "event_log.txt"

typedef struct {
    time_t timestamp;
    char event[256];
} LogEntry;

static FILE *log_file = NULL;

void init_logger() {
    log_file = fopen(LOG_FILE_NAME, "a+");
    if (log_file == NULL) {
        fprintf(stderr, "Error: Failed to open log file.\n");
        exit(1);
    }
}

void log_event(const char *event) {
    LogEntry entry;
    time(&entry.timestamp);
    strncpy(entry.event, event, sizeof(entry.event));
    fseek(log_file, 0, SEEK_END);
    if (ftell(log_file) >= MAX_LOG_SIZE) {
        fprintf(stderr, "Warning: Log file reached maximum size.\n");
        ftruncate(fileno(log_file), 0);
        fseek(log_file, 0, SEEK_SET);
    }
    fwrite(&entry, sizeof(LogEntry), 1, log_file);
    fflush(log_file);
}

void print_log(int num_entries) {
    LogEntry entry;
    rewind(log_file);
    for (int i = 0; i < num_entries && fread(&entry, sizeof(LogEntry), 1, log_file) == 1; i++) {
        printf("%s - %s\n", ctime(&entry.timestamp), entry.event);
    }
}

int main() {
    init_logger();

    log_event("Program started.");

    sleep(5);

    log_event("Some event happened.");

    sleep(10);

    print_log(2);

    log_event("Program finished.");

    fclose(log_file);
    return 0;
}