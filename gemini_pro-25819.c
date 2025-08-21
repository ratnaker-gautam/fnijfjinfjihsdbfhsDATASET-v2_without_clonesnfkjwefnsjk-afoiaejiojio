//GEMINI-pro DATASET v1.0 Category: Password management ; Style: Linus Torvalds
// Linus Torvalds style password management

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define PWFILE "/etc/passwd"

int main(int argc, char *argv[])
{
    int fd;
    char buf[1024];
    char *username, *password;

    if (argc != 3) {
        printf("Usage: %s <username> <password>\n", argv[0]);
        exit(1);
    }

    username = argv[1];
    password = argv[2];

    fd = open(PWFILE, O_RDWR);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    while (read(fd, buf, sizeof(buf)) > 0) {
        char *line = strtok(buf, "\n");
        while (line != NULL) {
            char *fields[7];
            int i;

            for (i = 0; i < 7; i++) {
                fields[i] = strtok(line, ":");
                if (fields[i] == NULL) {
                    break;
                }
                line = NULL;
            }

            if (strcmp(fields[0], username) == 0) {
                if (strcmp(fields[1], password) == 0) {
                    printf("Login successful.\n");
                    close(fd);
                    return 0;
                } else {
                    printf("Invalid password.\n");
                    close(fd);
                    return 1;
                }
            }

            line = strtok(NULL, "\n");
        }
    }

    printf("User not found.\n");
    close(fd);
    return 1;
}