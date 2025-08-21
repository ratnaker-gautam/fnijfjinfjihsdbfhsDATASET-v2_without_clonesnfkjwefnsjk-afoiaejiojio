//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>

#define MAX_LINE_LEN 1024
#define LOG_FILE "/var/log/syslog"

struct log_entry {
    time_t timestamp;
    pid_t pid;
    int level;
    char message[MAX_LINE_LEN];
};

void parse_log_line(char *line, struct log_entry *entry) {
    char *token[5];
    int i;

    strtok(line, "[<]: ");
    strtok(NULL, " ");

    sscanf(strtok(NULL, " "), "%ld", &entry->timestamp);
    strtok(NULL, " ");

    sscanf(strtok(NULL, " "), "%d", &entry->level);
    strtok(NULL, " ");

    i = 0;
    while ((token[i] = strtok(NULL, " ")) != NULL) {
        if (i > 2) {
            strncpy(entry->message, token[i], sizeof(entry->message) - 1);
            break;
        }
    }

    entry->message[sizeof(entry->message) - 1] = '\0';
}

int main(void) {
    int fd;
    struct stat file_stat;
    struct log_entry entry;
    char line[MAX_LINE_LEN];
    size_t len;

    if (stat(LOG_FILE, &file_stat) < 0) {
        perror("Error getting file stats");
        exit(EXIT_FAILURE);
    }

    fd = open(LOG_FILE, O_RDONLY);
    if (fd < 0) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    while ((len = read(fd, line, MAX_LINE_LEN)) > 0) {
        if (line[len - 1] == '\n') line[len - 1] = '\0';

        parse_log_line(line, &entry);

        printf("[%ld] PID: %ld, Level: %d, Message: %s\n", entry.timestamp, entry.pid, entry.level, entry.message);
    }

    if (len < 0) {
        perror("Error reading log file");
        exit(EXIT_FAILURE);
    }

    close(fd);
    exit(EXIT_SUCCESS);
}