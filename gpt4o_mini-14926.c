//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <pthread.h>

#define LOG_FILE "ids_log.txt"
#define MAX_ENTRIES 100
#define THRESHOLD 5
#define SLEEP_TIME 3

typedef struct {
    char ip_address[16];
    int count;
    time_t last_access;
} access_entry;

access_entry log_entries[MAX_ENTRIES];
int log_count = 0;
pthread_mutex_t log_mutex;

void init_log() {
    pthread_mutex_lock(&log_mutex);
    memset(log_entries, 0, sizeof(log_entries));
    log_count = 0;
    pthread_mutex_unlock(&log_mutex);
}

void write_log(const char *ip) {
    pthread_mutex_lock(&log_mutex);
    time_t current_time = time(NULL);
    
    // Check if IP already exists in log
    for (int i = 0; i < log_count; i++) {
        if (strcmp(log_entries[i].ip_address, ip) == 0) {
            log_entries[i].count++;
            log_entries[i].last_access = current_time;
            if (log_entries[i].count > THRESHOLD) {
                printf("Alert! Potential intrusion detected from IP: %s\n", ip);
            }
            pthread_mutex_unlock(&log_mutex);
            return;
        }
    }

    // If new IP, add to log
    if (log_count < MAX_ENTRIES) {
        strncpy(log_entries[log_count].ip_address, ip, sizeof(log_entries[log_count].ip_address) - 1);
        log_entries[log_count].count = 1;
        log_entries[log_count].last_access = current_time;
        log_count++;
    } else {
        printf("Log is full, cannot log new IP: %s\n", ip);
    }
    pthread_mutex_unlock(&log_mutex);
}

void *monitor_activity(void *param) {
    char ip_buffer[16];

    while (1) {
        int fd = open("ip_activity.txt", O_RDONLY);
        if (fd == -1) {
            perror("Error opening file");
            return NULL;
        }

        char buffer[256];
        while (read(fd, buffer, sizeof(buffer) - 1) > 0) {
            buffer[strcspn(buffer, "\n")] = 0; // Remove newline
            write_log(buffer);
        }

        close(fd);
        sleep(SLEEP_TIME);
    }
    return NULL;
}

void save_logs() {
    pthread_mutex_lock(&log_mutex);
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file) {
        for (int i = 0; i < log_count; i++) {
            fprintf(log_file, "IP: %s, Count: %d, Last Access: %s", 
          log_entries[i].ip_address, log_entries[i].count, ctime(&log_entries[i].last_access));
        }
        fclose(log_file);
    }
    pthread_mutex_unlock(&log_mutex);
}

int main(int argc, char *argv[]) {
    if (pthread_mutex_init(&log_mutex, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return 1;
    }

    init_log();

    pthread_t monitor_thread;
    if (pthread_create(&monitor_thread, NULL, monitor_activity, NULL) != 0) {
        printf("Failed to create thread\n");
        return 1;
    }

    // Run for a specific duration or until manually terminated
    for (int i = 0; i < 60; i++) { // Run for 60 seconds
        sleep(1);
    }

    // Save logs before exiting
    save_logs();

    // Cleanup and exit
    pthread_cancel(monitor_thread);
    pthread_join(monitor_thread, NULL);
    pthread_mutex_destroy(&log_mutex);
    return 0;
}