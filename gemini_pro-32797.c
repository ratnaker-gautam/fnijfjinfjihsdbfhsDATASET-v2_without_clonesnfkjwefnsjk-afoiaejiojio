//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <regex.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_LINE_LEN 1024
#define MAX_PATTERN_LEN 1024
#define MAX_PATH_LEN 1024
#define MAX_LOG_LEN 1024 * 1024

char *log_filename;
char *pattern;
char *log_buffer;
char *log_buffer_end;
regex_t regex;
int fd;
int log_len;

void paranoid_check(int condition, char *message) {
    if (!condition) {
        fprintf(stderr, "Error: %s\n", message);
        exit(EXIT_FAILURE);
    }
}

int paranoid_open(char *filename, int flags) {
    int fd = open(filename, flags);
    paranoid_check(fd != -1, "Could not open file");
    return fd;
}

void paranoid_close(int fd) {
    int rc = close(fd);
    paranoid_check(rc == 0, "Could not close file");
}

int paranoid_read(int fd, void *buffer, size_t nbytes) {
    int rc = read(fd, buffer, nbytes);
    paranoid_check(rc != -1, "Could not read from file");
    return rc;
}

void paranoid_regex_compile(char *pattern) {
    int rc = regcomp(&regex, pattern, REG_EXTENDED);
    paranoid_check(rc == 0, "Could not compile regex");
}

void paranoid_regex_free() {
    regfree(&regex);
}

int paranoid_regex_match(char *string) {
    int rc = regexec(&regex, string, 0, NULL, 0);
    return rc == 0;
}

void paranoid_log_read() {
    log_len = paranoid_read(fd, log_buffer, MAX_LOG_LEN);
    paranoid_check(log_len > 0, "Could not read log");
    log_buffer_end = log_buffer + log_len;
}

void paranoid_log_analyze() {
    char *ptr = log_buffer;
    while (ptr < log_buffer_end) {
        char *line_end = strchr(ptr, '\n');
        if (line_end == NULL) {
            line_end = log_buffer_end;
        }
        *line_end = '\0';
        if (paranoid_regex_match(ptr)) {
            printf("Match: %s\n", ptr);
        }
        ptr = line_end + 1;
    }
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <log_filename> <pattern>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    log_filename = argv[1];
    pattern = argv[2];

    paranoid_regex_compile(pattern);
    fd = paranoid_open(log_filename, O_RDONLY);
    log_buffer = malloc(MAX_LOG_LEN);
    paranoid_check(log_buffer != NULL, "Could not allocate memory for log buffer");
    paranoid_log_read();
    paranoid_log_analyze();
    paranoid_regex_free();
    paranoid_close(fd);
    free(log_buffer);
    return 0;
}