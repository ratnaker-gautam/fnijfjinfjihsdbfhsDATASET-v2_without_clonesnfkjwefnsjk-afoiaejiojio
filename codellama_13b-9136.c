//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: paranoid
/*
 * Paranoid System Event Logger
 *
 * Logs all system events to a secure location
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define SECURE_FILE_PATH "/var/log/paranoid_log"

int main(void)
{
    int fd;
    char buffer[BUFSIZ];

    // Open the secure file for writing
    fd = open(SECURE_FILE_PATH, O_WRONLY | O_CREAT | O_APPEND, 0600);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Log the system events
    while (1) {
        // Read the system event
        if (read(STDIN_FILENO, buffer, BUFSIZ) == -1) {
            perror("read");
            exit(1);
        }

        // Write the system event to the secure file
        if (write(fd, buffer, BUFSIZ) == -1) {
            perror("write");
            exit(1);
        }
    }

    // Close the secure file
    if (close(fd) == -1) {
        perror("close");
        exit(1);
    }

    return 0;
}