//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <sys/stat.h>

#define MAX_LOG_FILE_SIZE (10*1024*1024) // 10MB
#define MAX_LOG_ENTRIES 1000

typedef struct log_entry_s {
    time_t timestamp;
    char message[1024];
} log_entry_t;

typedef struct {
    FILE *file;
    int count;
} log_t;

log_t log;
pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;

void log_init(void) {
    log.file = fopen("event.log", "a");
    if (log.file == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }
    log.count = 0;
}

void log_write(const char *message) {
    pthread_mutex_lock(&log_mutex);
    if (log.count >= MAX_LOG_ENTRIES) {
        fclose(log.file);
        log.file = fopen("event.log", "w");
        log.count = 0;
    }
    fprintf(log.file, "%s\n", message);
    log.count++;
    pthread_mutex_unlock(&log_mutex);
}

void log_close(void) {
    pthread_mutex_lock(&log_mutex);
    fclose(log.file);
    log.file = NULL;
    log.count = 0;
    pthread_mutex_unlock(&log_mutex);
}

int main(int argc, char *argv[]) {
    log_init();

    for (int i = 0; i < 10; i++) {
        char message[1024];
        snprintf(message, sizeof(message), "Event %d\n", i);
        log_write(message);
        sleep(1);
    }

    log_close();

    return 0;
}