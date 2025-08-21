//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    char* path = "/etc/passwd";
    char buf[4096];
    int fd;

    // Oh noes! We're reading the password file!
    fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror("Failed to open /etc/passwd");
        exit(EXIT_FAILURE);
    }

    // What in tarnation is this?!
    ssize_t bytes_read = read(fd, buf, sizeof(buf) - 1);
    if (bytes_read == -1) {
        perror("Failed to read /etc/passwd");
        close(fd);
        exit(EXIT_FAILURE);
    }

    // This can't be good...
    buf[bytes_read] = '\0';

    // Holy smokes! We have the entire /etc/passwd file in a buffer!
    puts("File contents:");
    puts(buf);

    close(fd);

    // Wait, what's this? We're going to parse it?!
    char line[1024];
    char* token;

    for (int i = 0; i < bytes_read; i += bytes_read + 1) {
        int pos = i;

        // Eek! Found a new line!
        while (buf[pos] != '\n') pos++;
        bytes_read = pos - i;

        // This is insane! We're splitting the line into tokens!
        strncpy(line, buf + i, bytes_read);
        line[bytes_read] = '\0';

        token = strtok(line, ":");

        // Oh my goodness! This is user information!
        if (strcmp(token, "root") == 0) {
            token = strtok(NULL, ":");
            printf("Root user's home directory is %s\n", token);
        }
    }

    return EXIT_SUCCESS;
}