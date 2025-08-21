//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    int fd;
    char buf[1024];
    int n;
    int idle = 0;
    int user = 0;
    int system = 0;
    int nice = 0;
    int iowait = 0;
    int irq = 0;
    int softirq = 0;
    int steal = 0;
    int guest = 0;
    int guest_nice = 0;
    int count = 0;

    fd = open("/proc/stat", O_RDONLY);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    while (1) {
        n = read(fd, buf, sizeof(buf));
        if (n < 0) {
            perror("read");
            return EXIT_FAILURE;
        }

        sscanf(buf, "cpu %d %d %d %d %d %d %d %d %d %d", &idle, &user, &system, &nice, &iowait, &irq, &softirq, &steal, &guest, &guest_nice);

        count++;

        printf("CPU usage: %d%% idle, %d%% user, %d%% system, %d%% nice, %d%% iowait, %d%% irq, %d%% softirq, %d%% steal, %d%% guest, %d%% guest_nice\n",
               idle * 100 / (idle + user + system + nice + iowait + irq + softirq + steal + guest + guest_nice),
               user * 100 / (idle + user + system + nice + iowait + irq + softirq + steal + guest + guest_nice),
               system * 100 / (idle + user + system + nice + iowait + irq + softirq + steal + guest + guest_nice),
               nice * 100 / (idle + user + system + nice + iowait + irq + softirq + steal + guest + guest_nice),
               iowait * 100 / (idle + user + system + nice + iowait + irq + softirq + steal + guest + guest_nice),
               irq * 100 / (idle + user + system + nice + iowait + irq + softirq + steal + guest + guest_nice),
               softirq * 100 / (idle + user + system + nice + iowait + irq + softirq + steal + guest + guest_nice),
               steal * 100 / (idle + user + system + nice + iowait + irq + softirq + steal + guest + guest_nice),
               guest * 100 / (idle + user + system + nice + iowait + irq + softirq + steal + guest + guest_nice),
               guest_nice * 100 / (idle + user + system + nice + iowait + irq + softirq + steal + guest + guest_nice));

        sleep(1);
    }

    close(fd);

    return EXIT_SUCCESS;
}