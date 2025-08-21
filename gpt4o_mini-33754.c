//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Define maximum buffer size and log file
#define BUFFER_SIZE 1024
#define INTRUSION_LOG "intrusion_log.txt"

// Function prototypes
void initialize_log();
void log_intrusion(const char *message);
void monitor_system();
void signal_handler(int sig);
void check_file_access(const char *filename);
void check_process_activity();

char *watched_files[] = {
    "/etc/passwd",
    "/etc/shadow",
    "/var/log/secure",
    NULL
};

int main() {
    // Initialize the log
    initialize_log();

    // Setting up signal handling for abnormal termination
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    // Start monitoring the system
    printf("Starting Intrusion Detection System...\n");
    monitor_system();

    return 0;
}

void initialize_log() {
    FILE *logfile = fopen(INTRUSION_LOG, "w");
    if (logfile == NULL) {
        perror("Failed to initialize log file");
        exit(EXIT_FAILURE);
    }
    fclose(logfile);
}

void log_intrusion(const char *message) {
    FILE *logfile = fopen(INTRUSION_LOG, "a");
    if (logfile == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    time_t now;
    time(&now);
    fprintf(logfile, "[%s] %s\n", ctime(&now), message);
    fclose(logfile);
}

void signal_handler(int sig) {
    printf("Received signal %d, exiting...\n", sig);
    exit(EXIT_SUCCESS);
}

void monitor_system() {
    while (1) {
        // Monitor file access
        for (int i = 0; watched_files[i] != NULL; i++) {
            check_file_access(watched_files[i]);
        }

        // Monitor process activity
        check_process_activity();

        // Sleep for a while before next iteration
        sleep(10);
    }
}

void check_file_access(const char *filename) {
    struct stat fileStat;
    if (stat(filename, &fileStat) != 0) {
        // Log if unable to access the file
        char message[BUFFER_SIZE];
        snprintf(message, sizeof(message), "Alert: Cannot access file %s", filename);
        log_intrusion(message);
        return;
    }

    // Check if the file has been modified
    static time_t last_access_time[3]; // Store last access times
    static int initialized[3] = {0};

    int index = 0;
    while (watched_files[index] != NULL) {
        if (strcmp(watched_files[index], filename) == 0) {
            if (!initialized[index]) {
                last_access_time[index] = fileStat.st_mtime;
                initialized[index] = 1;
            } else if (last_access_time[index] < fileStat.st_mtime) {
                // Log if file has been modified
                char message[BUFFER_SIZE];
                snprintf(message, sizeof(message), "Alert: File %s has been modified!", filename);
                log_intrusion(message);
                last_access_time[index] = fileStat.st_mtime;
            }
            break;
        }
        index++;
    }
}

void check_process_activity() {
    int fd = open("/proc/self/stat", O_RDONLY); // Just to demonstrate process monitoring
    if (fd == -1) {
        log_intrusion("Cannot access process information.");
        return;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1);
    if (bytesRead == -1) {
        log_intrusion("Failed to read process information.");
    } else {
        buffer[bytesRead] = '\0'; // Null terminate the string
        // Here we could implement further analysis of process activity
    }

    close(fd);
}