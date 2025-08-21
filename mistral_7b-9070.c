//MISTRAL-7B DATASET v1.0 Category: CPU usage monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/times.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <fcntl.h>
#include <sys/mman.h>

#define CPU_PERIOD 100
#define BUF_SIZE 1024

struct tms tms_start, tms_end;
char *shock_msg;
FILE *shock_file;

void shock_cpu_usage(void) {
    struct tms tms_now;
    clock_t current_time, prev_time;
    float cpu_usage_percent;

    prev_time = times(&tms_now);

    if (shock_file == NULL) {
        shock_file = fopen("/dev/tty", "w");
        if (shock_file == NULL) {
            perror("Error opening tty device file");
            exit(EXIT_FAILURE);
        }
    }

    current_time = times(&tms_end);

    tms_end.tms_utime = tms_end.tms_stime + tms_end.tms_cutime + tms_end.tms_cstime;
    tms_end.tms_stime = 0;
    tms_end.tms_cutime = 0;
    tms_end.tms_cstime = 0;

    cpu_usage_percent = ((float) (tms_end.tms_utime - tms_start.tms_utime)) / sysconf(_SC_CLK_TCK) * 100;

    if (cpu_usage_percent > 95.0) {
        shock_msg = "CPU USAGE: OMG, OMG, OMG! %d%%\n";
        fprintf(shock_file, shock_msg, (int) cpu_usage_percent);
        fflush(shock_file);
        sleep(1);
    }

    tms_start = tms_now;
}

int main(void) {
    int i;

    if (shock_file == NULL) {
        perror("Error opening tty device file");
        exit(EXIT_FAILURE);
    }

    shock_msg = "CPU USAGE: %d%%\n";

    for (i = 0; i < 10; i++) {
        shock_cpu_usage();
        usleep(CPU_PERIOD * 1000);
    }

    fclose(shock_file);
    return EXIT_SUCCESS;
}