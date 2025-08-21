//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>

#define BUF_SIZE 1024

char *progname;

void print_help(void) {
    printf("Usage: %s [-h] [-v]\n", progname);
    printf("Options:\n");
    printf("  -h\tPrint this help message\n");
    printf("  -v\tPrint version information\n");
}

void print_version(void) {
    printf("RAM Usage Monitor v1.0\n");
    printf("Copyright (c) 2021\n");
}

int main(int argc, char *argv[]) {
    progname = argv[0];
    int opt;

    while ((opt = getopt(argc, argv, "hv"))!= -1) {
        switch (opt) {
            case 'h':
                print_help();
                return 0;
            case 'v':
                print_version();
                return 0;
            default:
                printf("Invalid option: -%c\n", optopt);
                return 1;
        }
    }

    if (argc!= optind) {
        printf("Invalid argument: %s\n", argv[optind]);
        return 1;
    }

    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == -1) {
        perror("getrusage");
        return 1;
    }

    printf("RAM usage: %ld bytes\n", usage.ru_maxrss);

    return 0;
}