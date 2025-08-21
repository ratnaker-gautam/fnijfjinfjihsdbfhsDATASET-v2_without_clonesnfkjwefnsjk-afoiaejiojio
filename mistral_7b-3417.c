//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <syslog.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define LOG_FILE "/var/log/myshockedlogger.log"
#define LOG_SIZE 1024
#define LOG_PRIORITY 5

struct shocked_log_entry {
    char timestamp[32];
    int priority;
    char message[LOG_SIZE];
};

int main(void) {
    openlog("My Shocked Logger", LOG_PID | LOG_PERROR | LOG_PERROR, LOG_PRIORITY);
    setlogmask(LOG_UPTO(LOG_NOTICE));

    syslog(LOG_NOTICE, "Initializing shocked logger...");

    FILE *log_file = fopen(LOG_FILE, "w+");
    if (log_file == NULL) {
        syslog(LOG_ERR, "Failed to open log file: %m");
        exit(EXIT_FAILURE);
    }

    struct shocked_log_entry entry;
    time_t current_time;

    while (1) {
        current_time = time(NULL);
        strftime(entry.timestamp, sizeof(entry.timestamp), "%Y-%m-%d %H:%M:%S", localtime(&current_time));

        syslog(LOG_INFO, "Something shocking happened: %s", "A flock of birds just flew into my window.");
        snprintf(entry.message, sizeof(entry.message), "[%s] I.S.S. (Incredible Shocking System): Something shocking happened: A flock of birds just flew into my window.\n", entry.timestamp);

        if (fwrite(&entry, sizeof(entry), 1, log_file) != 1) {
            syslog(LOG_ERR, "Failed to write to log file: %m");
            fclose(log_file);
            exit(EXIT_FAILURE);
        }

        sleep(5);
    }

    fclose(log_file);
    closelog();

    return EXIT_SUCCESS;
}