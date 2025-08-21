//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <sys/statvfs.h>
#include <dirent.h>
#include <string.h>

void print_disk_usage(const char *mount_point) {
    struct statvfs stat;

    if (statvfs(mount_point, &stat) != 0) {
        // Error handling
        perror("statvfs failed");
        return;
    }

    long total = stat.f_blocks * stat.f_frsize;
    long used = (stat.f_blocks - stat.f_bfree) * stat.f_frsize;
    long available = stat.f_bavail * stat.f_frsize;

    printf("Mount Point: %s\n", mount_point);
    printf("Total: %ld bytes\n", total);
    printf("Used: %ld bytes\n", used);
    printf("Available: %ld bytes\n\n", available);
}

void analyze_mount_points() {
    FILE *fp = popen("mount | awk '{print $3}'", "r");
    if (fp == NULL) {
        perror("popen failed");
        return;
    }

    char mount_point[256];
    while (fgets(mount_point, sizeof(mount_point), fp) != NULL) {
        // Remove newline character from mount point
        size_t len = strlen(mount_point);
        if (len > 0 && mount_point[len - 1] == '\n') {
            mount_point[len - 1] = '\0';
        }

        print_disk_usage(mount_point);
    }

    pclose(fp);
}

int main() {
    printf("Disk Space Analyzer\n");
    printf("====================\n\n");

    analyze_mount_points();

    return 0;
}