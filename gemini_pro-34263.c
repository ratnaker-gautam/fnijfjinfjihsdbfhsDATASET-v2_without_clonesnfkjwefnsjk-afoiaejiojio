//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main() {
    int fd;
    char buf[4096];
    char *ptr;

    fd = open("/proc/meminfo", O_RDONLY);
    if (fd < 0) {
        perror("open /proc/meminfo");
        return 1;
    }

    while (read(fd, buf, sizeof(buf)) > 0) {
        ptr = strstr(buf, "MemTotal:");
        if (ptr != NULL) {
            ptr += strlen("MemTotal:");
            while (*ptr == ' ') {
                ptr++;
            }
            printf("Total RAM: %s\n", ptr);
            break;
        }
    }

    close(fd);

    fd = open("/proc/self/status", O_RDONLY);
    if (fd < 0) {
        perror("open /proc/self/status");
        return 1;
    }

    while (read(fd, buf, sizeof(buf)) > 0) {
        ptr = strstr(buf, "VmSize:");
        if (ptr != NULL) {
            ptr += strlen("VmSize:");
            while (*ptr == ' ') {
                ptr++;
            }
            printf("Process resident memory: %s\n", ptr);
            break;
        }

        ptr = strstr(buf, "VmRSS:");
        if (ptr != NULL) {
            ptr += strlen("VmRSS:");
            while (*ptr == ' ') {
                ptr++;
            }
            printf("Process physical memory: %s\n", ptr);
            break;
        }
    }

    close(fd);

    return 0;
}