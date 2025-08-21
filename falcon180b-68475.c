//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/statvfs.h>

#define VERSION "1.0"
#define AUTHOR "CyberPunk"

char *program_name;

void print_usage() {
    printf("Usage: %s [options]\n", program_name);
    printf("Options:\n");
    printf("  -h, --help\t\tDisplay this help message\n");
    printf("  -v, --version\t\tDisplay version information\n");
}

void print_version() {
    printf("%s, version %s\n", AUTHOR, VERSION);
}

int main(int argc, char **argv) {
    program_name = argv[0];

    int opt;
    while ((opt = getopt(argc, argv, "hv"))!= -1) {
        switch (opt) {
            case 'h':
                print_usage();
                break;
            case 'v':
                print_version();
                break;
            default:
                printf("Invalid option: -%c\n", optopt);
                print_usage();
                exit(1);
        }
    }

    if (optind >= argc) {
        print_usage();
        exit(1);
    }

    char *mount_point = argv[optind];

    struct statvfs buf;
    if (statvfs(mount_point, &buf) == -1) {
        perror("statvfs");
        exit(1);
    }

    printf("Mount Point: %s\n", mount_point);
    printf("Total Space: %lld bytes\n", buf.f_blocks * buf.f_frsize);
    printf("Available Space: %lld bytes\n", buf.f_bavail * buf.f_frsize);
    printf("Used Space: %lld bytes\n", (buf.f_blocks - buf.f_bavail) * buf.f_frsize);

    return 0;
}