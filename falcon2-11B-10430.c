//Falcon2-11B DATASET v1.0 Category: CPU usage monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <string.h>

#define PROGNAME "CpuUsageMonitor"

void usage(char *argv0)
{
    printf("Usage: %s [OPTION]... [PROG]...\n", argv0);
    printf("   -h, --help      print this help and exit\n");
    printf("   -s, --show       show cpu usage\n");
    printf("   -t, --total      show total cpu usage\n");
}

void get_cpu_usage(int *percent, int *total)
{
    *percent = sysconf(_SC_CLK_TCK);
    *total = sysconf(_SC_NPROCESSORS_ONLN);
}

int main(int argc, char *argv[])
{
    int percent;
    int total;
    int option_index = 0;

    while (1) {
        int c = getopt(argc, argv, "hs:t");
        if (c == -1)
            break;
        switch (c) {
            case 'h':
                usage(PROGNAME);
                exit(0);
            case's':
                get_cpu_usage(&percent, &total);
                printf("CPU usage: %d%%\n", percent);
                break;
            case 't':
                get_cpu_usage(&percent, &total);
                printf("Total CPU usage: %d%%\n", percent * total);
                break;
            default:
                usage(PROGNAME);
                exit(1);
        }
    }
    return 0;
}