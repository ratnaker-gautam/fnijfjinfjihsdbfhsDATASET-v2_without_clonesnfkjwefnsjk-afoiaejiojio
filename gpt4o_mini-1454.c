//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <pwd.h>
#include <grp.h>
#include <signal.h>

#define MAX_FILES 128
#define LOGFILE "intrusion_log.txt"

typedef struct {
    char filename[256];
    time_t last_access_time;
    int access_count;
} FileInfo;

FileInfo files[MAX_FILES];
int monitored_file_count = 0;

void log_event(const char *event) {
    FILE *log_file = fopen(LOGFILE, "a");
    if (log_file == NULL) {
        fprintf(stderr, "Error opening log file. Access may have been breached!\n");
        exit(EXIT_FAILURE);
    }
    time_t now = time(NULL);
    fprintf(log_file, "[%s] %s\n", ctime(&now), event);
    fclose(log_file);
}

void monitor_file(const char *filename) {
    strcpy(files[monitored_file_count].filename, filename);
    files[monitored_file_count].last_access_time = 0;
    files[monitored_file_count].access_count = 0;
    monitored_file_count++;
    log_event("Monitoring a new file: ");
    log_event(filename);
}

void check_file_access(const char *filename) {
    struct stat file_stat;
    
    if (stat(filename, &file_stat) != 0) {
        log_event("File not found or access denied: ");
        log_event(filename);
        return;
    }

    for (int i = 0; i < monitored_file_count; i++) {
        if (strcmp(files[i].filename, filename) == 0) {
            files[i].access_count++;
            files[i].last_access_time = file_stat.st_mtime;

            char log_msg[512];
            snprintf(log_msg, sizeof(log_msg),
                     "File %s accessed. Total access count: %d.",
                     filename, files[i].access_count);
            log_event(log_msg);
            return;
        }
    }

    log_event("Unauthorized access to an unknown file: ");
    log_event(filename);
}

void signal_handler(int signum) {
    log_event("Termination signal received. Possible malicious activity detected!");
    exit(EXIT_FAILURE);
}

int main() {
    signal(SIGINT, signal_handler); // Handle Ctrl+C
    signal(SIGTERM, signal_handler); // Handle Termination signal

    // Initialize with files of interest.
    monitor_file("/etc/passwd");
    monitor_file("/etc/shadow");
    monitor_file("/etc/hosts");

    printf("Intrusion Detection System Initialized.\n");

    while (1) {
        char input[512];

        printf("Enter the filename to check for access (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character
        
        if (strcmp(input, "exit") == 0) {
            log_event("Exiting Intrusion Detection System. Stay safe!");
            break;
        }

        check_file_access(input); // Check if the file was accessed
    }

    return 0;
}