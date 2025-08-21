//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define INTERVAL 1 // Time interval in seconds

void print_usage(char* program_name) {
    fprintf(stdout, "Usage: %s [OPTION]\n", program_name);
    fprintf(stdout, "Options:\n");
    fprintf(stdout, "    -h : Print this help message\n");
    fprintf(stdout, "    -v : Print version information\n");
}

void print_version() {
    fprintf(stdout, "Happy RAM Monitor v1.0\n");
}

int main(int argc, char* argv[]) {
    int opt;
    while ((opt = getopt(argc, argv, "hv"))!= -1) {
        switch (opt) {
            case 'h':
                print_usage(argv[0]);
                return 0;
            case 'v':
                print_version();
                return 0;
            default:
                fprintf(stdout, "Invalid option: -%c\n", optopt);
                print_usage(argv[0]);
                return 1;
        }
    }

    if (argc - optind!= 0) {
        fprintf(stdout, "Invalid argument(s): ");
        while (optind < argc) {
            fprintf(stdout, "%s ", argv[optind]);
            optind++;
        }
        fprintf(stdout, "\n");
        print_usage(argv[0]);
        return 1;
    }

    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);

    printf("RAM usage: %ld bytes\n", usage.ru_maxrss);

    int interval_ms = INTERVAL * 1000;
    while (1) {
        usleep(interval_ms);
        getrusage(RUSAGE_SELF, &usage);
        printf("\rRAM usage: %ld bytes", usage.ru_maxrss);
        fflush(stdout);
    }

    return 0;
}