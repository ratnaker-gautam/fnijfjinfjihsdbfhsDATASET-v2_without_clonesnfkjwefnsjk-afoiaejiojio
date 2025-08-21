//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define LOG_FILE "intrusion_log.txt"
#define BUFFER_SIZE 1024
#define THRESHOLD 5

void log_event(const char *event) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    time_t now = time(NULL);
    fprintf(log_file, "[%s] %s\n", ctime(&now), event);
    fclose(log_file);
}

void handle_intrusion(const char *ip_address) {
    char event_message[BUFFER_SIZE];
    snprintf(event_message, sizeof(event_message), "Intrusion detected from IP: %s", ip_address);
    log_event(event_message);
    printf("ALERT: %s\n", event_message);
}

int check_authentication_failed(const char *msg) {
    return strstr(msg, "Failed password for invalid user") != NULL ||
           strstr(msg, "Failed password for") != NULL;
}

void monitor_log_file(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open log file for monitoring");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    off_t offset = 0;

    while (1) {
        ssize_t bytes_read = read(fd, buffer + offset, BUFFER_SIZE - offset - 1);
        if (bytes_read < 0) {
            perror("Failed to read from log file");
            close(fd);
            exit(EXIT_FAILURE);
        }
        // Update offset
        offset += bytes_read;
        buffer[offset] = '\0';  // Null-terminate buffer

        char *line = strtok(buffer, "\n");
        while (line != NULL) {
            if (check_authentication_failed(line)) {
                char *ip_address = strrchr(line, ' '); // Assume IP is last in the line
                if (ip_address != NULL) {
                    ip_address+=1; // Move past space
                    handle_intrusion(ip_address);
                }
            }
            line = strtok(NULL, "\n");
        }
        
        // Reset buffer and offset for next reading
        offset = 0;
    }

    close(fd);
}

void signal_handler(int signum) {
    printf("Received signal %d, shutting down...\n", signum);
    exit(EXIT_SUCCESS);
}

int main() {
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    log_event("Intrusion Detection System started");

    const char *log_filename = "/var/log/auth.log";  // Make sure your system logs to this file
    monitor_log_file(log_filename);

    return 0;
}