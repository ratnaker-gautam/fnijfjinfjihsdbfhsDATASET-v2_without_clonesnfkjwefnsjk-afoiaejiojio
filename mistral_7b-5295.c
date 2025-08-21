//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define LOG_FILE "/var/log/custom_app.log"
#define LOG_PERM 0644

int main(void) {
    int fd;
    struct stat file_stat;
    char *ident = "CustomApp";

    openlog(ident, LOG_PID | LOG_PERROR, LOG_LOCAL0);

    if (access(LOG_FILE, F_OK) != -1) {
        if (stat(LOG_FILE, &file_stat) == 0) {
            if (S_ISREG(file_stat.st_mode)) {
                fd = open(LOG_FILE, O_WRONLY | O_APPEND);
                if (fd > 0) {
                    closelog();
                    fprintf(stderr, "Failed to close log file after opening it.\n");
                    exit(EXIT_FAILURE);
                }
                syslog(LOG_INFO, "Log file already exists. Using syslog instead.");
            } else {
                syslog(LOG_ERR, "Invalid file type for log file.");
                exit(EXIT_FAILURE);
            }
        } else {
            syslog(LOG_ERR, "Failed to check log file status.");
            exit(EXIT_FAILURE);
        }
    } else {
        fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_TRUNC, LOG_PERM);
        if (fd > 0) {
            closelog();
            fprintf(stderr, "Failed to close log file after opening it.\n");
            exit(EXIT_FAILURE);
        }
        syslog(LOG_INFO, "Creating log file.");
    }

    syslog(LOG_INFO, "Program started.");

    // Your code here

    syslog(LOG_INFO, "Program ended.");

    closelog();
    close(fd);

    return EXIT_SUCCESS;
}