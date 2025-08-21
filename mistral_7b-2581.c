//MISTRAL-7B DATASET v1.0 Category: URL Sanitizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>
#include <stdint.h>
#include <stdbool.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>
#include <time.h>

#define MAX_LEN 1024

bool is_alnum(char c) {
    return isalnum(c);
}

void sanitize_string(char *str) {
    int len = strlen(str);
    int i;

    for (i = 0; i < len; i++) {
        if (!is_alnum(str[i])) {
            str[i] = '_';
        }
    }
}

char *read_input(char *buf, int size) {
    int i = 0;
    char c;

    while (true) {
        if (feof(stdin)) {
            if (i == 0) {
                fprintf(stderr, "Error: No input provided.\n");
                exit(EXIT_FAILURE);
            }
            return buf;
        }

        c = getc(stdin);

        if (c == EOF || c == '\n') {
            buf[i] = '\0';
            return buf;
        }

        if (i < size - 1) {
            buf[i] = c;
            i++;
        } else {
            fprintf(stderr, "Error: Input too long.\n");
            exit(EXIT_FAILURE);
        }
    }
}

int main() {
    char input[MAX_LEN];
    char sanitized[MAX_LEN];
    int fd;
    pid_t pid;

    signal(SIGPIPE, SIG_IGN);

    printf("***** SHOCKED C URL SANITIZER *****\n");
    printf("Please enter a URL to sanitize: ");

    read_input(input, MAX_LEN);
    sanitize_string(input);

    printf("Sanitized URL: %s\n", input);

    fd = open("sanitized.txt", O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    pid = fork();

    if (pid == 0) { // Child process
        write(fd, input, strlen(input));
        close(fd);
        execlp("/bin/sh", "sh", "-c", "echo \"$(cat sanitized.txt)\" | curl -s -w '%{http_code}\n' -X GET \"http://example.com/%s\"", input, NULL);
        perror("Error executing command");
        exit(EXIT_FAILURE);
    } else if (pid > 0) { // Parent process
        close(fd);
        wait(NULL);
    } else { // Fork failed
        perror("Error forking process");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}