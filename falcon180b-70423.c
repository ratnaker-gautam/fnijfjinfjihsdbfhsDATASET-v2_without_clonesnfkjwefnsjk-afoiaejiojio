//Falcon-180B DATASET v1.0 Category: System event logger ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUF_SIZE 4096

void write_to_file(char *file_name, char *log_entry) {
    int fd;
    int ret;
    char buf[BUF_SIZE];

    fd = open(file_name, O_APPEND | O_CREAT | O_WRONLY, 0644);

    if (fd == -1) {
        printf("Error: Failed to open file.\n");
        exit(1);
    }

    ret = snprintf(buf, BUF_SIZE, "%s\n", log_entry);

    if (ret == -1) {
        printf("Error: Failed to write to buffer.\n");
        exit(1);
    }

    write(fd, buf, ret);

    close(fd);
}

void log_event(char *event_type, char *event_message) {
    struct tm *tm;
    char time_buf[64];

    time_t now = time(NULL);
    tm = localtime(&now);

    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", tm);

    char log_entry[512];

    snprintf(log_entry, sizeof(log_entry), "[%s] %s: %s\n", time_buf, event_type, event_message);

    write_to_file("event_log.txt", log_entry);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s [event_type] [event_message]\n", argv[0]);
        exit(1);
    }

    char *event_type = argv[1];
    char *event_message = argv[2];

    log_event(event_type, event_message);

    printf("Event logged successfully.\n");

    return 0;
}