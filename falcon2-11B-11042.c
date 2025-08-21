//Falcon2-11B DATASET v1.0 Category: CPU usage monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>

#define PERIOD_IN_SEC 1

void usage() {
    printf("usage: cpu_usage [-a] [-h]\n");
    printf("-a, --all: display all available CPUs\n");
    printf("-h, --help: show this help message and exit\n");
}

int main(int argc, char *argv[]) {
    int option_count = 0;
    int option_index = 0;
    int all_cpus = 0;

    struct rusage usage_before, usage_after;
    struct timeval start_time, end_time;

    while ((option_index = getopt(argc, argv, "ha"))!= -1) {
        switch (option_index) {
            case 'a':
                all_cpus = 1;
                break;
            case 'h':
            default:
                usage();
                return 0;
        }
    }

    if (all_cpus) {
        printf("All CPUs:\n");
        for (int i = 0; i < 8; i++) {
            getrusage(RUSAGE_SELF, &usage_before);
            gettimeofday(&start_time, NULL);

            sleep(PERIOD_IN_SEC);

            gettimeofday(&end_time, NULL);
            getrusage(RUSAGE_SELF, &usage_after);

            printf("CPU %d: %d.%d%% (%d.%d sec)\n", i,
                    (int)(end_time.tv_sec - start_time.tv_sec) * 100 / PERIOD_IN_SEC,
                    (int)(end_time.tv_usec - start_time.tv_usec) / 1000,
                    (int)usage_after.ru_utime.tv_sec * 1000 / PERIOD_IN_SEC,
                    (int)usage_after.ru_utime.tv_usec / 1000);
        }
    } else {
        getrusage(RUSAGE_SELF, &usage_before);
        gettimeofday(&start_time, NULL);

        sleep(PERIOD_IN_SEC);

        gettimeofday(&end_time, NULL);
        getrusage(RUSAGE_SELF, &usage_after);

        printf("CPU usage: %d.%d%% (%d.%d sec)\n",
                (int)(end_time.tv_sec - start_time.tv_sec) * 100 / PERIOD_IN_SEC,
                (int)(end_time.tv_usec - start_time.tv_usec) / 1000,
                (int)usage_after.ru_utime.tv_sec * 1000 / PERIOD_IN_SEC,
                (int)usage_after.ru_utime.tv_usec / 1000);
    }

    return 0;
}