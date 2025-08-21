//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024

void log_event(char* event) {
    FILE* log_file = fopen("intrusion_detection_log.txt", "a");
    if (log_file == NULL) {
        printf("Error opening log file\n");
        return;
    }

    fprintf(log_file, "%s\n", event);
    fclose(log_file);
}

int is_intrusion(char* line) {
    if (strstr(line, "root")!= NULL && strstr(line, "password")!= NULL) {
        log_event("Possible intrusion detected: root password attempt");
        return 1;
    }

    if (strstr(line, "admin")!= NULL && strstr(line, "login")!= NULL) {
        log_event("Possible intrusion detected: admin login attempt");
        return 1;
    }

    return 0;
}

int main() {
    char buffer[BUFFER_SIZE];
    int fd;
    int bytes_read;

    fd = open("/var/log/auth.log", O_RDONLY);
    if (fd == -1) {
        printf("Error opening auth.log\n");
        return 1;
    }

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE))!= 0) {
        buffer[bytes_read] = '\0';
        if (is_intrusion(buffer)) {
            sleep(5);
        }
    }

    close(fd);
    return 0;
}