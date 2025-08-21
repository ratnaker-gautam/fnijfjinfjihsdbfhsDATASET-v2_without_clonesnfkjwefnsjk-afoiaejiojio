//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include <string.h>
#include <math.h>

#define TOTAL_SPACE 1024 * 1024 * 1024 // 1GB
#define THRESHOLD 0.8 // 80% threshold

void print_usage(char* program_name) {
    printf("Usage: %s [OPTIONS]\n", program_name);
    printf("Options:\n");
    printf("-h\tPrint help\n");
    printf("-v\tPrint version\n");
}

int main(int argc, char** argv) {
    int c;
    while ((c = getopt(argc, argv, "hv"))!= -1) {
        switch (c) {
            case 'h':
                print_usage(argv[0]);
                return 0;
            case 'v':
                printf("Version 1.0\n");
                return 0;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }

    struct statvfs statvfs_buf;
    if (statvfs("/", &statvfs_buf) == -1) {
        perror("statvfs");
        return 1;
    }

    double total_space = statvfs_buf.f_blocks * statvfs_buf.f_frsize;
    double free_space = statvfs_buf.f_bavail * statvfs_buf.f_frsize;
    double used_space = total_space - free_space;

    double ram_used = (double)sysconf(_SC_PHYS_PAGES) * sysconf(_SC_PAGE_SIZE) / (1024 * 1024);
    double ram_free = (double)sysconf(_SC_AVPHYS_PAGES) * sysconf(_SC_PAGE_SIZE) / (1024 * 1024);
    double ram_total = ram_used + ram_free;

    double ram_percentage_used = (ram_used / ram_total) * 100;
    double disk_percentage_used = (used_space / total_space) * 100;

    printf("RAM usage: %.2f%%\n", ram_percentage_used);
    printf("Disk usage: %.2f%%\n", disk_percentage_used);

    if (ram_percentage_used >= THRESHOLD || disk_percentage_used >= THRESHOLD) {
        printf("WARNING: System resources are running low!\n");
    }

    return 0;
}