//Falcon2-11B DATASET v1.0 Category: RAM usage monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <math.h>

int main() {
    printf("O Romeo, Romeo, wherefore art thou Romeo?\n");
    printf("Deny thy father and refuse thy name;\n");
    printf("Or if thou wilt not, be but sworn my love,\n");
    printf("And I'll no longer be a Capulet.\n");

    int fd;
    struct rusage usage;
    struct timeval start_time, end_time;
    double start_time_secs, end_time_secs, elapsed_time;

    if ((fd = open("/proc/self/status", O_RDONLY)) == -1) {
        perror("open");
        return 1;
    }

    if (fstat(fd, &start_time) == -1) {
        perror("fstat");
        return 1;
    }

    getrusage(RUSAGE_SELF, &usage);
    start_time_secs = start_time.tv_sec + start_time.tv_usec / 1000000.0;
    printf("My RAM usage is %.2f MB\n", usage.ru_maxrss / 1024.0 / 1024.0);

    if (gettimeofday(&end_time, NULL) == -1) {
        perror("gettimeofday");
        return 1;
    }

    end_time_secs = end_time.tv_sec + end_time.tv_usec / 1000000.0;
    elapsed_time = end_time_secs - start_time_secs;
    printf("My RAM usage in %f seconds is %.2f MB\n", elapsed_time, usage.ru_maxrss / 1024.0 / 1024.0);

    close(fd);
    return 0;
}