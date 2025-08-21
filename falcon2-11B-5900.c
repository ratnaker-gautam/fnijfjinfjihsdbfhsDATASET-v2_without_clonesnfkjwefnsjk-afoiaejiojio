//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <errno.h>

void read_log(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open log file");
        exit(1);
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
        // Process each line of the log file
        process_line(buffer);
    }

    close(fd);
}

void process_line(char *line) {
    // Parse the line and extract the relevant information
    char *key = strtok(line, ":");
    char *value = strtok(NULL, ":");

    // Process the key and value as needed
    if (strcmp(key, "ip") == 0) {
        printf("Request from %s\n", value);
    } else if (strcmp(key, "status") == 0) {
        if (strcmp(value, "200") == 0) {
            printf("Request successful\n");
        } else if (strcmp(value, "404") == 0) {
            printf("Request failed\n");
        } else {
            printf("Unknown status code: %s\n", value);
        }
    } else if (strcmp(key, "url") == 0) {
        printf("Request for %s\n", value);
    } else {
        printf("Unknown key: %s\n", key);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log file>\n", argv[0]);
        exit(1);
    }

    read_log(argv[1]);

    return 0;
}