//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/statvfs.h>

#define VERSION "1.0"

void print_usage() {
    printf("RAM Usage Monitor %s\n", VERSION);
    printf("Usage:./monitor [OPTIONS]\n");
    printf("Options:\n");
    printf("-h, --help\t\tDisplay this help message\n");
    printf("-i, --interval\t\tInterval in seconds between checks (default: 10)\n");
    printf("-t, --threshold\t\tMemory usage threshold percentage (default: 80)\n");
}

int main(int argc, char *argv[]) {
    int interval = 10;
    int threshold = 80;
    char *endptr;

    while (1) {
        int c = getopt(argc, argv, "hi:t:");
        if (c == -1) {
            break;
        }

        switch (c) {
            case 'h':
                print_usage();
                return 0;
            case 'i':
                interval = atoi(optarg);
                break;
            case 't':
                threshold = atoi(optarg);
                break;
            default:
                print_usage();
                return 1;
        }
    }

    if (optind < argc) {
        printf("Invalid argument: %s\n", argv[optind]);
        print_usage();
        return 1;
    }

    while (1) {
        struct statvfs stat;
        if (statvfs("/dev/shm", &stat) == -1) {
            perror("statvfs");
            exit(1);
        }

        double total = stat.f_blocks * stat.f_frsize;
        double used = total - stat.f_bavail * stat.f_frsize;
        double percentage = used / total * 100.0;

        if (percentage >= threshold) {
            printf("RAM usage is at %.2f%%\n", percentage);
        }

        sleep(interval);
    }

    return 0;
}