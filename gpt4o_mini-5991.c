//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statvfs.h>

#define MAX_MOUNTS 10
#define PATH_SIZE 256

typedef struct {
    char mount_point[PATH_SIZE];
    unsigned long total_space;
    unsigned long free_space;
    unsigned long used_space;
} DiskSpace;

void analyze_disk_space(DiskSpace *disk) {
    struct statvfs stat;

    if (statvfs(disk->mount_point, &stat) != 0) {
        perror("Error getting file system statistics");
        return;
    }

    disk->total_space = stat.f_blocks * stat.f_frsize;
    disk->free_space = stat.f_bfree * stat.f_frsize;
    disk->used_space = disk->total_space - disk->free_space;
}

void print_disk_space_info(DiskSpace *disk) {
    printf("Mount Point: %s\n", disk->mount_point);
    printf("Total Space: %lu bytes (%.2f GB)\n", disk->total_space, (float)disk->total_space / (1024 * 1024 * 1024));
    printf("Free Space: %lu bytes (%.2f GB)\n", disk->free_space, (float)disk->free_space / (1024 * 1024 * 1024));
    printf("Used Space: %lu bytes (%.2f GB)\n", disk->used_space, (float)disk->used_space / (1024 * 1024 * 1024));
    printf("Percentage Used: %.2f%%\n\n", (float)disk->used_space / disk->total_space * 100);
}

void peaceful_message() {
    printf("=== Peaceful Disk Space Overview ===\n");
    printf("Nature teaches us the importance of balance. Let's keep our digital world tidy and harmonious.\n\n");
}

void display_all_mounted_partitions() {
    FILE *fp;
    char path[PATH_SIZE];
    char mount_info[PATH_SIZE];
    DiskSpace disks[MAX_MOUNTS];
    int count = 0;

    fp = popen("mount | awk '{print $3}'", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        return;
    }

    while (fgets(path, sizeof(path)-1, fp) != NULL && count < MAX_MOUNTS) {
        path[strcspn(path, "\n")] = 0; // Remove newline character
        strcpy(disks[count].mount_point, path);
        analyze_disk_space(&disks[count]);
        count++;
    }
    pclose(fp);

    peaceful_message();
    for (int i = 0; i < count; i++) {
        print_disk_space_info(&disks[i]);
    }
}

int main() {
    display_all_mounted_partitions();
    printf("=== End of Disk Analysis ===\n");
    return 0;
}