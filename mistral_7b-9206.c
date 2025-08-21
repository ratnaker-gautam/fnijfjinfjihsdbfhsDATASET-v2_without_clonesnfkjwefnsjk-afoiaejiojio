//MISTRAL-7B DATASET v1.0 Category: CPU usage monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/sysinfo.h>
#include <time.h>
#include <string.h>

#define CPU_PERCENT_FILE "/proc/stat/cpu/stat"
#define IDLE_STATE 3
#define TOTAL_STATE 0
#define USER_STATE 2
#define NUM_CPU_STATES 4

void get_cpu_usage(char *buf) {
    int idle = 0, total = 0, user = 0, nice = 0, iowait = 0, system = 0, intr = 0, cpu = 0;

    sscanf(buf, "%d %d %d %d %d %d %d %d", &idle, &user, &nice, &iowait, &system, &intr, &cpu, &cpu);

    total = idle + user + nice + iowait + system + intr;
    idle *= 100;
    idle /= total;

    sprintf(buf, "%.2f%%", (float)idle / 100.0);
}

int main() {
    struct stat file_stat;
    char buf[128];
    int fd = open(CPU_PERCENT_FILE, O_RDONLY);
    char prev_cpu_usage[32];
    int i;

    if (fd < 0) {
        perror("Unable to open cpu usage file.");
        exit(EXIT_FAILURE);
    }

    while (1) {
        read(fd, buf, sizeof(buf));

        get_cpu_usage(buf);
        printf("Current CPU usage: %s\n", buf);

        strcpy(prev_cpu_usage, buf);

        for (i = 0; i < 5; i++) {
            sleep(1);
            read(fd, buf, sizeof(buf));
            get_cpu_usage(buf);

            if (strcmp(prev_cpu_usage, buf) != 0) {
                printf("CPU usage has changed.\n");
                break;
            }
        }
    }

    close(fd);
    return 0;
}