//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: artistic
/*
 * System event logger example program
 *
 * This program logs system events to a file.
 *
 * Usage:
 *      system_event_logger [<logfile>]
 *
 * where <logfile> is the file to write the logs to.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <syslog.h>

#define BUFSIZE 4096
#define MAX_LOG_LEN 1024

int main(int argc, char *argv[]) {
    int fd, ret;
    char buf[BUFSIZE];
    char *logfile = "/var/log/system.log";
    char log_msg[MAX_LOG_LEN];

    if (argc > 1) {
        logfile = argv[1];
    }

    if ((fd = open(logfile, O_WRONLY | O_CREAT | O_APPEND, 0644)) == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    while (1) {
        ret = read(0, buf, BUFSIZE);
        if (ret <= 0) {
            break;
        }

        // Parse the system event log message
        char *msg = strtok(buf, "\n");
        if (msg != NULL) {
            snprintf(log_msg, MAX_LOG_LEN, "%s\n", msg);
            write(fd, log_msg, strlen(log_msg));
        }
    }

    close(fd);

    return 0;
}