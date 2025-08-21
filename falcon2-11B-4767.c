//Falcon2-11B DATASET v1.0 Category: Disk space analyzer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

void usage(char* program) {
    fprintf(stderr, "Usage: %s [-d | -r | -s] <directory>\n", program);
    fprintf(stderr, "-d: display disk usage details\n");
    fprintf(stderr, "-r: display disk usage in raw format\n");
    fprintf(stderr, "-s: display summary of disk usage\n");
    exit(EXIT_FAILURE);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        usage(argv[0]);
    }

    char* directory = argv[1];
    int opt = 0;
    while ((opt = getopt(argc, argv, "drs"))!= -1) {
        switch (opt) {
            case 'd':
                diskUsageDetails(directory);
                break;
            case 'r':
                diskUsageRaw(directory);
                break;
            case's':
                diskUsageSummary(directory);
                break;
            case '?':
                usage(argv[0]);
            default:
                usage(argv[0]);
        }
    }
    return 0;
}

void diskUsageDetails(char* directory) {
    // implementation details for disk usage details
}

void diskUsageRaw(char* directory) {
    // implementation details for disk usage raw format
}

void diskUsageSummary(char* directory) {
    // implementation details for disk usage summary
}