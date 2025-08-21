//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <fcntl.h>

int main() {
    int fd = open("/proc/self/statm", O_RDONLY);
    if (fd == -1) {
        printf("Error opening /proc/self/statm\n");
        exit(1);
    }

    char statm_data[1024];
    ssize_t bytes_read = read(fd, statm_data, sizeof(statm_data));
    close(fd);

    if (bytes_read == -1) {
        printf("Error reading from /proc/self/statm\n");
        exit(1);
    }

    char *token = strtok(statm_data, " ");
    int num_tokens = 0;
    while (token!= NULL) {
        num_tokens++;
        token = strtok(NULL, " ");
    }

    if (num_tokens!= 7) {
        printf("Unexpected number of tokens in /proc/self/statm\n");
        exit(1);
    }

    int rss_pages = atoi(strtok(statm_data, " "));
    int vsz_pages = atoi(strtok(NULL, " "));
    int shared_pages = atoi(strtok(NULL, " "));
    int text_pages = atoi(strtok(NULL, " "));
    int lib_pages = atoi(strtok(NULL, " "));
    int data_pages = atoi(strtok(NULL, " "));
    int dt_pages = atoi(strtok(NULL, " "));

    printf("RSS: %d pages\n", rss_pages);
    printf("VmSize: %d pages\n", vsz_pages);
    printf("Shared: %d pages\n", shared_pages);
    printf("Text: %d pages\n", text_pages);
    printf("Lib: %d pages\n", lib_pages);
    printf("Data: %d pages\n", data_pages);
    printf("Dt: %d pages\n", dt_pages);

    return 0;
}