//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <string.h>

#define PROC_STAT_PATH "/proc/stat"
#define PROC_CPUINFO_PATH "/proc/cpuinfo"

typedef unsigned long long timestamp_t;
timestamp_t get_timestamp() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000000 + tv.tv_usec;
}

int main() {
    int fd1, fd2;
    timestamp_t t1, t2;
    timestamp_t idle1[9], idle2[9], total1[9], total2[9];
    double usage[9];

    fd1 = open(PROC_STAT_PATH, O_RDONLY);
    if (fd1 < 0) {
        perror("open /proc/stat");
        return -1;
    }

    fd2 = open(PROC_CPUINFO_PATH, O_RDONLY);
    if (fd2 < 0) {
        perror("open /proc/cpuinfo");
        return -1;
    }

    char cpuinfo[1024];
    int num_cpus = 0;
    while (read(fd2, cpuinfo, sizeof(cpuinfo)) > 0) {
        if (strstr(cpuinfo, "processor")) {
            num_cpus++;
        }
    }

    close(fd2);

    while (1) {
        t1 = get_timestamp();

        for (int i = 0; i < num_cpus; i++) {
            char buf[1024];
            lseek(fd1, 0, SEEK_SET);
            read(fd1, buf, sizeof(buf));
            sscanf(buf, "cpu%d %llu %llu %llu %llu %llu %llu %llu %llu %llu",
                &i, &idle1[i], &total1[i], &total1[i], &total1[i], &total1[i], &total1[i],
                &total1[i], &total1[i], &total1[i]);
        }

        sleep(1);

        t2 = get_timestamp();

        for (int i = 0; i < num_cpus; i++) {
            char buf[1024];
            lseek(fd1, 0, SEEK_SET);
            read(fd1, buf, sizeof(buf));
            sscanf(buf, "cpu%d %llu %llu %llu %llu %llu %llu %llu %llu %llu",
                &i, &idle2[i], &total2[i], &total2[i], &total2[i], &total2[i], &total2[i],
                &total2[i], &total2[i], &total2[i]);
        }

        for (int i = 0; i < num_cpus; i++) {
            usage[i] = (1.0 - (idle2[i] - idle1[i]) * 1.0 / (total2[i] - total1[i])) * 100.0;
            printf("CPU%d: %.1f%%\n", i, usage[i]);
        }
    }

    close(fd1);

    return 0;
}