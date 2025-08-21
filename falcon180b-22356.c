//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>
#include <string.h>

#define BUFF_SIZE 1024

int main(int argc, char *argv[]) {
    char buff[BUFF_SIZE];
    FILE *fp;
    int pid = getpid();
    int fd = open("/proc/self/stat", O_RDONLY);
    if (fd == -1) {
        printf("Error opening file\n");
        exit(1);
    }
    fseek(fp, 0, SEEK_SET);
    fread(buff, sizeof(char), BUFF_SIZE, fp);
    close(fd);
    int usage = 0;
    char *token = strtok(buff, " ");
    while (token!= NULL) {
        if (strcmp(token, "utime") == 0) {
            token = strtok(NULL, " ");
            usage = atoi(token);
            break;
        }
        token = strtok(NULL, " ");
    }
    int prev_usage = usage;
    while (1) {
        sleep(1);
        fd = open("/proc/self/stat", O_RDONLY);
        if (fd == -1) {
            printf("Error opening file\n");
            exit(1);
        }
        fseek(fp, 0, SEEK_SET);
        fread(buff, sizeof(char), BUFF_SIZE, fp);
        close(fd);
        token = strtok(buff, " ");
        while (token!= NULL) {
            if (strcmp(token, "utime") == 0) {
                token = strtok(NULL, " ");
                int curr_usage = atoi(token);
                printf("CPU Usage: %.2f%%\n", (float)((curr_usage - prev_usage) / (float)curr_usage) * 100);
                prev_usage = curr_usage;
                break;
            }
            token = strtok(NULL, " ");
        }
    }
    return 0;
}