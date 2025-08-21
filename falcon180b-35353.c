//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: Cyberpunk
#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<unistd.h>
#include<string.h>
#include<sys/time.h>
#include<sys/resource.h>
#include<errno.h>
#include<ctype.h>

#define BUFFER_SIZE 1024

void print_cpu_usage(float cpu_percent) {
    int bar_width = 50;
    int bar_count = (int) (cpu_percent / 2);

    printf("\r");
    for (int i = 0; i < bar_count; i++) {
        printf("#");
    }

    for (int i = bar_count; i < bar_width; i++) {
        printf(" ");
    }

    printf("\r");
}

int main() {
    int fd = open("/proc/stat", O_RDONLY);

    if (fd == -1) {
        printf("Failed to open /proc/stat\n");
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read = read(fd, buffer, BUFFER_SIZE);

    if (bytes_read == -1) {
        printf("Failed to read /proc/stat\n");
        return 1;
    }

    close(fd);

    char *token = strtok(buffer, " ");
    while (token!= NULL) {
        if (strcmp(token, "cpu") == 0) {
            token = strtok(NULL, " ");
            while (token!= NULL) {
                if (isdigit(token[0])) {
                    int cpu_percent = atoi(token);
                    print_cpu_usage((float) cpu_percent / 100.0);
                }
                token = strtok(NULL, " ");
            }
        } else {
            token = strtok(NULL, " ");
        }
    }

    return 0;
}