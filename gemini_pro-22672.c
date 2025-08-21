//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <signal.h>

#define BUF_SIZE 1024

int main() {
    int fd;
    char buf[BUF_SIZE];
    time_t t;

    // Open the log file
    fd = open("log.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1) {
        perror("open()");
        exit(1);
    }

    // Write a header to the log file
    t = time(NULL);
    snprintf(buf, BUF_SIZE, "Log started at %s\n", ctime(&t));
    write(fd, buf, strlen(buf));

    // Loop forever, reading from stdin and writing to the log file
    while (1) {
        // Read from stdin
        int n = read(0, buf, BUF_SIZE);
        if (n == -1) {
            perror("read()");
            exit(1);
        }

        // Write to the log file
        t = time(NULL);
        snprintf(buf, BUF_SIZE, "%s: %s", ctime(&t), buf);
        write(fd, buf, strlen(buf));

        // Check for any suspicious activity
        if (strstr(buf, "root") != NULL) {
            // Log the suspicious activity
            snprintf(buf, BUF_SIZE, "Suspicious activity: %s", buf);
            write(fd, buf, strlen(buf));
        }
    }

    // Close the log file
    close(fd);

    return 0;
}