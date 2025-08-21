//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_SAMPLES 100
#define SAMPLE_INTERVAL 5

typedef struct {
    time_t timestamp;
    unsigned long long ram_usage;
} Sample;

int main() {
    int fd = open("/proc/self/statm", O_RDONLY);
    if (fd == -1) {
        printf("Error opening /proc/self/statm\n");
        return 1;
    }

    unsigned long long ram_usage = 0;
    if (fstatvfs(fd, NULL)!= -1) {
        struct statvfs buf;
        fstatvfs(fd, &buf);
        ram_usage = buf.f_blocks * buf.f_bsize;
    }

    close(fd);

    Sample samples[MAX_SAMPLES];
    int sample_count = 0;

    while (1) {
        sleep(SAMPLE_INTERVAL);

        fd = open("/proc/self/statm", O_RDONLY);
        if (fd == -1) {
            printf("Error opening /proc/self/statm\n");
            return 1;
        }

        unsigned long long new_ram_usage = 0;
        if (fstatvfs(fd, NULL)!= -1) {
            struct statvfs buf;
            fstatvfs(fd, &buf);
            new_ram_usage = buf.f_blocks * buf.f_bsize;
        }

        close(fd);

        if (sample_count >= MAX_SAMPLES) {
            sample_count = 0;
        }

        samples[sample_count].timestamp = time(NULL);
        samples[sample_count].ram_usage = new_ram_usage;

        sample_count++;
    }

    return 0;
}