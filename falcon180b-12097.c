//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>

#define PROGRAM_NAME "RAM Usage Monitor"
#define VERSION "1.0"
#define AUTHOR "Your Name Here"

void print_usage() {
    printf("Usage: %s [-hv]\n", PROGRAM_NAME);
    printf("  -h: Print this help message\n");
    printf("  -v: Print program version\n");
}

void print_version() {
    printf("%s Version %s\n", PROGRAM_NAME, VERSION);
    printf("Author: %s\n", AUTHOR);
}

int main(int argc, char *argv[]) {
    int c;
    int show_help = 0;
    int show_version = 0;

    while ((c = getopt(argc, argv, "hv"))!= -1) {
        switch (c) {
            case 'h':
                show_help = 1;
                break;
            case 'v':
                show_version = 1;
                break;
            default:
                printf("Invalid option: -%c\n", c);
                return 1;
        }
    }

    if (show_help) {
        print_usage();
        return 0;
    }

    if (show_version) {
        print_version();
        return 0;
    }

    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);

    double total_memory = (double) usage.ru_maxrss / 1024;
    double used_memory = (double) usage.ru_ixrss / 1024;

    printf("Total Memory: %.2f KB\n", total_memory);
    printf("Used Memory: %.2f KB\n", used_memory);

    return 0;
}